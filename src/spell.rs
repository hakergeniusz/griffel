//! Spell checking via the pure-Rust `zspell` library, which reads the
//! standard hunspell/myspell dictionary files (`.dic` + `.aff`) directly.
//! This replaces the previous direct `enchant-2` FFI: no C library is
//! linked and the module is entirely safe Rust. The editor applies
//! underline tags itself (unchanged).

use std::collections::HashMap;
use std::path::PathBuf;
use std::sync::Mutex;

/// Shared handle to the loaded dictionaries. Building a dictionary parses
/// its `.dic`/`.aff` files, so each language is built once and cached;
/// word checking happens on worker threads, so the cache sits behind a
/// mutex.
#[derive(Clone)]
pub struct SpellChecker {
    dicts: std::sync::Arc<Mutex<HashMap<String, zspell::Dictionary>>>,
}

impl SpellChecker {
    pub fn new() -> Option<Self> {
        Some(Self {
            dicts: std::sync::Arc::new(Mutex::new(HashMap::new())),
        })
    }

    /// Directories searched for hunspell/myspell dictionaries, in order.
    fn dictionary_dirs() -> Vec<PathBuf> {
        let mut dirs: Vec<PathBuf> = Vec::new();
        if let Ok(xdg) = std::env::var("XDG_DATA_DIRS") {
            for d in xdg.split(':').filter(|d| !d.is_empty()) {
                dirs.push(std::path::Path::new(d).join("hunspell"));
                dirs.push(std::path::Path::new(d).join("myspell/dicts"));
            }
        }
        dirs.push(PathBuf::from("/usr/share/hunspell"));
        dirs.push(PathBuf::from("/usr/share/myspell/dicts"));
        if let Ok(home) = std::env::var("HOME") {
            dirs.push(std::path::Path::new(&home).join(".local/share/hunspell"));
        }
        dirs
    }

    /// All available dictionary languages, e.g. `["en_US", "de_DE", …]`:
    /// every `.dic` file that has a sibling `.aff` file in the standard
    /// hunspell/myspell directories.
    pub fn available_languages(&self) -> Vec<String> {
        let mut langs: Vec<String> = Vec::new();
        for dir in Self::dictionary_dirs() {
            let Ok(entries) = std::fs::read_dir(&dir) else {
                continue;
            };
            for entry in entries.flatten() {
                let name = entry.file_name();
                let Some(name) = name.to_str() else {
                    continue;
                };
                let Some(tag) = name.strip_suffix(".dic") else {
                    continue;
                };
                if tag.contains('-') || tag.is_empty() || langs.iter().any(|l| l == tag) {
                    continue;
                }
                if dir.join(format!("{tag}.aff")).is_file() {
                    langs.push(tag.to_owned());
                }
            }
        }
        langs.sort();
        langs
    }

    /// Whether `word` is considered misspelled in `lang`. Words longer
    /// than 256 bytes are never flagged (they are not words a reader
    /// spell-checks, and hunspell affix rules do not apply to them).
    pub fn is_misspelled(&self, lang: Option<&str>, word: &str) -> bool {
        if word.len() > 256 {
            return false;
        }
        let mut dicts = self.dicts.lock().unwrap();
        let Some(dict) = Self::dict_for(&mut dicts, lang) else {
            return false;
        };
        !dict.check_word(word)
    }

    /// Spelling suggestions for `word` in `lang` (empty when the word is
    /// correct, no dictionary is available, or nothing is close).
    pub fn suggestions(&self, lang: Option<&str>, word: &str) -> Vec<String> {
        let mut dicts = self.dicts.lock().unwrap();
        let Some(dict) = Self::dict_for(&mut dicts, lang) else {
            return Vec::new();
        };
        dict.entry(word)
            .suggest()
            .map(|list| list.into_iter().map(str::to_owned).collect())
            .unwrap_or_default()
    }

    fn dict_for<'a>(
        dicts: &'a mut HashMap<String, zspell::Dictionary>,
        lang: Option<&str>,
    ) -> Option<&'a zspell::Dictionary> {
        let lang = lang.map(str::to_owned).unwrap_or_else(Self::default_language);
        // Only successful builds are cached: if the dictionary files are
        // installed later, the next lookup retries instead of serving a
        // permanently cached failure.
        if !dicts.contains_key(&lang) {
            if let Some(built) = Self::build(&lang) {
                dicts.insert(lang.clone(), built);
            }
        }
        dicts.get(&lang)
    }

    /// Parse `{tag}.dic` + `{tag}.aff` from the dictionary directories,
    /// decoding both files from the encoding the `.aff` declares.
    fn build(tag: &str) -> Option<zspell::Dictionary> {
        for dir in Self::dictionary_dirs() {
            let dic_path = dir.join(format!("{tag}.dic"));
            let aff_path = dir.join(format!("{tag}.aff"));
            let (Ok(dic_bytes), Ok(aff_bytes)) = (
                std::fs::read(&dic_path),
                std::fs::read(&aff_path),
            ) else {
                continue;
            };
            let (aff, dic) = decode_dictionary(&aff_bytes, &dic_bytes);
            if let Ok(dict) = zspell::builder()
                .config_str(&aff)
                .dict_str(&dic)
                .build()
            {
                return Some(dict);
            }
        }
        None
    }

    fn default_language() -> String {
        std::env::var("LANG")
            .ok()
            .and_then(|l| l.split('.').next().map(str::to_owned))
            .unwrap_or_else(|| "en_US".into())
    }
}

/// Decode a hunspell `.aff` + `.dic` byte pair to UTF-8 strings, honoring
/// the encoding declared by the affix file's `SET` line (commonly
/// `ISO8859-2`, `KOI8-R`, or `windows-1251` for system dictionaries, which
/// are not valid UTF-8). The decoded affix has its `SET` declaration
/// normalized to `UTF-8`, since zspell only accepts a fixed set of
/// encodings and the text it receives is UTF-8 by construction.
fn decode_dictionary(aff_bytes: &[u8], dic_bytes: &[u8]) -> (String, String) {
    let label = declared_encoding(aff_bytes);
    let dic = decode_bytes(dic_bytes, label.as_deref());
    let aff = normalize_set_encoding(&decode_bytes(aff_bytes, label.as_deref()));
    (aff, dic)
}

/// The token after `SET` in the affix file, if present. The header line
/// itself is ASCII in every encoding hunspell dictionaries declare.
fn declared_encoding(aff_bytes: &[u8]) -> Option<String> {
    for line in aff_bytes.split(|b| *b == b'\n') {
        let line = String::from_utf8_lossy(line);
        let trimmed = line.trim();
        for prefix in ["SET ", "SET\t"] {
            if let Some(rest) = trimmed.strip_prefix(prefix) {
                let token = rest.trim();
                if !token.is_empty() {
                    return Some(token.to_owned());
                }
            }
        }
    }
    None
}

fn decode_bytes(bytes: &[u8], label: Option<&str>) -> String {
    match label {
        Some(label) => {
            // encoding_rs maps the iso-8859-2 label to windows-1250, whose
            // letters sit at different bytes (e.g. ą, ś), so that family
            // gets an exact decode instead.
            let key: String = label
                .to_ascii_lowercase()
                .chars()
                .filter(|c| *c != '-' && *c != '_')
                .collect();
            if key == "iso88592" || key == "latin2" {
                return decode_iso8859_2(bytes);
            }
            match encoding_rs::Encoding::for_label(label.trim().as_bytes()) {
                Some(encoding) => encoding.decode(bytes).0.into_owned(),
                None => decode_fallback(bytes),
            }
        }
        None => decode_fallback(bytes),
    }
}

/// No declaration: hunspell dictionaries without `SET` are UTF-8 in
/// practice nowadays; fall back to windows-1252 (the superset of
/// ISO-8859-1) when the bytes are not valid UTF-8.
fn decode_fallback(bytes: &[u8]) -> String {
    String::from_utf8(bytes.to_vec())
        .unwrap_or_else(|_| encoding_rs::WINDOWS_1252.decode(bytes).0.into_owned())
}

/// Code points for bytes 0x80..=0xFF in ISO-8859-2.
const ISO8859_2_HIGH: [u32; 128] = [
    0x0080, 0x0081, 0x0082, 0x0083, 0x0084, 0x0085, 0x0086, 0x0087, 0x0088, 0x0089, 0x008A, 0x008B,
    0x008C, 0x008D, 0x008E, 0x008F, 0x0090, 0x0091, 0x0092, 0x0093, 0x0094, 0x0095, 0x0096, 0x0097,
    0x0098, 0x0099, 0x009A, 0x009B, 0x009C, 0x009D, 0x009E, 0x009F, 0x00A0, 0x0104, 0x02D8, 0x0141,
    0x00A4, 0x013D, 0x015A, 0x00A7, 0x00A8, 0x0160, 0x015E, 0x0164, 0x0179, 0x00AD, 0x017D, 0x017B,
    0x00B0, 0x0105, 0x02DB, 0x0142, 0x00B4, 0x013E, 0x015B, 0x02C7, 0x00B8, 0x0161, 0x015F, 0x0165,
    0x017A, 0x02DD, 0x017E, 0x017C, 0x0154, 0x00C1, 0x00C2, 0x0102, 0x00C4, 0x0139, 0x0106, 0x00C7,
    0x010C, 0x00C9, 0x0118, 0x00CB, 0x011A, 0x00CD, 0x00CE, 0x010E, 0x0110, 0x0143, 0x0147, 0x00D3,
    0x00D4, 0x0150, 0x00D6, 0x00D7, 0x0158, 0x016E, 0x00DA, 0x0170, 0x00DC, 0x00DD, 0x0162, 0x00DF,
    0x0155, 0x00E1, 0x00E2, 0x0103, 0x00E4, 0x013A, 0x0107, 0x00E7, 0x010D, 0x00E9, 0x0119, 0x00EB,
    0x011B, 0x00ED, 0x00EE, 0x010F, 0x0111, 0x0144, 0x0148, 0x00F3, 0x00F4, 0x0151, 0x00F6, 0x00F7,
    0x0159, 0x016F, 0x00FA, 0x0171, 0x00FC, 0x00FD, 0x0163, 0x02D9,
];

fn decode_iso8859_2(bytes: &[u8]) -> String {
    bytes
        .iter()
        .map(|&b| {
            if b < 0x80 {
                b as char
            } else {
                char::from_u32(ISO8859_2_HIGH[(b - 0x80) as usize]).unwrap_or('\u{FFFD}')
            }
        })
        .collect()
}

/// Rewrite any `SET ...` declaration in decoded affix text to `SET UTF-8`.
fn normalize_set_encoding(aff: &str) -> String {
    aff.lines()
        .map(|line| {
            let trimmed = line.trim_start();
            if trimmed == "SET" || trimmed.starts_with("SET ") || trimmed.starts_with("SET\t") {
                "SET UTF-8".to_owned()
            } else {
                line.to_owned()
            }
        })
        .collect::<Vec<_>>()
        .join("\n")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn iso8859_2_dictionary_decodes_and_builds() {
        // `gęślą` in ISO-8859-2 bytes, as in a system pl_PL dictionary.
        let aff: &[u8] = b"SET ISO8859-2\nFLAG long\n";
        let dic: &[u8] = b"\x67\xea\xb6\x6c\xb1\n";
        let (aff, dic) = decode_dictionary(aff, dic);
        assert!(aff.starts_with("SET UTF-8"), "{aff}");
        assert_eq!(dic.trim(), "gęślą");
        let dict = zspell::builder()
            .config_str(&aff)
            .dict_str(&dic)
            .build()
            .expect("decoded dictionary must build");
        assert!(dict.check_word("gęślą"));
    }

    #[test]
    fn basic_check() {
        let Some(sp) = SpellChecker::new() else {
            eprintln!("no spell checker available; skipping");
            return;
        };
        let langs = sp.available_languages();
        if langs.is_empty() {
            // No hunspell dictionary installed (e.g. hunspell-en-us
            // missing): the check is vacuous.
            eprintln!("no dictionaries available; skipping");
            return;
        }
        let lang = if langs.iter().any(|l| l.starts_with("en")) {
            Some("en_US")
        } else {
            langs.first().map(String::as_str)
        };
        assert!(!sp.is_misspelled(lang, "hello"));
        assert!(sp.is_misspelled(lang, "qqqqzzzzx"));
        let sugg = sp.suggestions(lang, "helo");
        assert!(sugg.iter().any(|s| s == "hello" || s.starts_with("hel")));
    }
}
