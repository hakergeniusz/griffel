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
    dicts: std::sync::Arc<Mutex<HashMap<String, Option<zspell::Dictionary>>>>,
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
        dicts: &'a mut HashMap<String, Option<zspell::Dictionary>>,
        lang: Option<&str>,
    ) -> Option<&'a zspell::Dictionary> {
        let lang = lang.map(str::to_owned).unwrap_or_else(Self::default_language);
        if !dicts.contains_key(&lang) {
            let built = Self::build(&lang);
            dicts.insert(lang.clone(), built);
        }
        dicts.get(&lang).and_then(|d| d.as_ref())
    }

    /// Parse `{tag}.dic` + `{tag}.aff` from the dictionary directories.
    fn build(tag: &str) -> Option<zspell::Dictionary> {
        for dir in Self::dictionary_dirs() {
            let dic_path = dir.join(format!("{tag}.dic"));
            let aff_path = dir.join(format!("{tag}.aff"));
            let (Ok(dic), Ok(aff)) = (
                std::fs::read_to_string(&dic_path),
                std::fs::read_to_string(&aff_path),
            ) else {
                continue;
            };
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

#[cfg(test)]
mod tests {
    use super::*;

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
