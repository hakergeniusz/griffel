# Griffel Blood rewrite - parity notes

Toolchain: Blood 0.0.26, `blood-gtk` v0.4.0, GTK 4 / libadwaita / GtkSourceView 5 /
WebKitGTK 6.0, optional runtime-loaded libspelling.

## Implemented in this pass

- **Formatting commands** (`editing.blood`, `main.blood`): bold, italic,
  strikethrough, heading cycle (1→2→3→none), Ctrl+1–6 explicit levels, bullet /
  numbered / checklist lists (toggle, checklist flip, continuation, conversion),
  block quote toggle, fenced/inline code, link URL handling, horizontal rule,
  table size picker (5×5, fixed-width tables), and image insertion with a file
  chooser (relative path within the document folder, percent-encoded path,
  caption from selection or file stem). Placeholders and wrapped/label/URL
  parts are selected after insertion; commands are single undo steps.
- **Spell checking** (`shim/griffel_shim.c`, `main.blood`): libspelling is loaded
  at runtime with `g_module_open` (no link dependency), so the app still runs
  when the library is absent. The checker uses the locale default only when a
  dictionary exists, otherwise the first language provided by the backend, and
  otherwise `en_US`. Focus Mode temporarily disables checking and restores it
  when left; F7 and the headerbar Spell toggle control it. If libspelling is
  missing, F7/toggle show a toast ("Spell checking is unavailable...") and the
  app continues normally. `GRIFFEL_DISABLE_SPELLCHECK=1` forces the fallback for
  testing. libenchant provider warnings are suppressed during probing so
  `G_DEBUG=fatal-warnings` smoke runs do not abort on missing optional plugins.
- **Keyboard / document actions**: Ctrl+N (new document in the single window),
  Ctrl+O, Ctrl+S, Ctrl+Shift+S (Save As), Ctrl+W / Ctrl+Q with an
  unsaved-changes dialog (Save / Discard / Cancel), Ctrl+F/H, Ctrl+P, Ctrl+D,
  Ctrl+T, Ctrl+B/I/U, Ctrl+Shift+D, Ctrl+R, Ctrl+1–6, F7, F11 (fullscreen),
  Escape closes dialogs/search. Save As pre-fills the document name with `.md`
  appended when missing. CLI file arguments open the first existing file;
  missing files log a warning. A second launch forwards activation to the
  running instance and exits instead of crashing.
- **Preview**: Pandoc conversion with safe built-in fallback, restricted
  `-raw_html` mode, `file:///` base URI so relative images resolve, raw-HTML
  warning page, all four layout modes using a persistent GtkPaned/GtkStack
  (no widget reparenting; windowed mode opens an auxiliary WebKit view),
  cleared-undo on open/recovery, and no soft wrapping in the editor.
- **Export**: all 19 formats in the advanced dialog, quick HTML/ODT/PDF
  exports, missing Typst/TeX guidance dialog, Copy HTML, `--resource-path`
  for the document folder, `--embed-resources` for self-contained HTML,
  initial folder set to the document folder, and an error dialog for export
  failures.
- **Recovery**: snapshots use the 5 s autosave period; zero/empty content is
  not snapshotted; a missing original file on recovery leaves the document
  unsaved with a banner explaining Save will prompt for a new location;
  startup CLI opening is skipped when a recovery snapshot was restored.
- **Files/UI**: file dialogs start in the document folder; open/save errors
  use a modal message dialog; recovery/unsaved dialogs are modal; editor gets
  keyboard focus on startup; headerbar gains New and Spell buttons; complete
  formatting toolbar with image and table picker.

## UI/window/appearance parity pass (`feat/griffel-ui-parity`)

Additive UI work; no editing/search/highlight/stats/export/recovery logic was
changed. New pure modules: `prefs.blood` (persistent `key=value` settings under
`$XDG_CONFIG_HOME/griffel/settings.conf`, same keys as the GSettings schema),
`appearance.blood` (scheme palettes, editor/preview CSS, adaptive font steps
and column math), `recents.blood` (markdown filtering, de-dup, search), and
`tutorial.blood` (the bundled tutorial embedded verbatim).

- **Preferences dialog** (Ctrl+, or main menu): live, persisted controls for
  spell check, large text, preview scroll sync, preview-on-startup; appearance
  scheme; preview security policy; and the five Markdown input flavors with a
  per-flavor documentation help button. All changes apply immediately.
- **Keyboard Shortcuts window**: a real `GtkShortcutsWindow` built from
  GtkBuilder XML (General / Modes & View / Find / Markdown / Editing), matching
  `docs/04-keyboard-shortcuts.md` for the shortcuts this build actually has.
- **About dialog**: `AdwAboutWindow` with name, icon, version, comments,
  website, issue tracker, developer/designer credits, MIT/X11 license and links.
- **Recents popover** on the Open menu button: backed by `GtkRecentManager`
  (entries registered on open/save; the app now sets its application name and
  supplies complete `GtkRecentData` so the bookmark serializer does not hit a
  NULL exec under `G_DEBUG=fatal-criticals`), filtered to Markdown, pruned of
  missing files, case-insensitive name search, per-row remove, empty state,
  plus Open Tutorial and Open File actions.
- **Built-in tutorial**: embedded `resources/tutorial/tutorial.md`, opened as a
  new unsaved document (never added to recents) from both the main menu and the
  recents popover.
- **Window geometry persistence**: width/height/maximized/fullscreen are
  restored at startup and saved on a 1 s tick (only when changed) and on quit.
- **Adaptive column**: Pango-measured monospace char width drives discrete font
  steps (with the larger-text step set), centering a 66-character column with
  equal left/right margins; recomputed when the editor width changes and on the
  large-text toggle. Focus Mode now changes only vertical margins so the
  centered column is preserved.
- **Appearance**: System/Light/Sepia/Dark selector in the main menu and
  Preferences; Adwaita color scheme, a single replaceable app stylesheet
  (editor paper/ink/caret/selection, sepia chrome override, toolbar card),
  live palette updates for every Markdown text tag, and scheme-aware preview
  stylesheets. Choice persists and reloads the preview.
- **Preview**: bidirectional proportional scroll sync (editor adjustment poll
  to WebKit `scrollTo`; WebKit scroll reports a fraction through the document
  title channel back to the editor adjustment), a context-menu filter removing
  Reload/Back/Forward/Stop from both web views, a crossfade stack transition
  and slide revealers, and a real security warning stack page in the windowed
  preview with working Load Restricted/Unrestricted buttons (the old build
  silently fell back to restricted rendering).
- **Drag and drop**: file-list and URL drop targets on the editor insert
  Markdown image/link syntax for dropped files/images and `[web page](url)` for
  remote URLs, at the drop point.
- **Header declutter**: secondary controls (Undo/Redo, the four mode toggles,
  Stats, Save As) moved into the main menu so the header fits the documented
  1000 px default width; the collapsed preview split now reclaims its width
  (panes may shrink), fixing a large blank pane when preview is off.
- **Dialog Escape**: custom auxiliary dialogs close on Escape via a key
  controller.

## Verification

- `blood check`: ok.
- `blood test --release`: **67/67 pass** (51 pre-existing + 16 new pure tests
  for prefs parse/serialize/paths/tables, palettes/CSS, adaptive font/column
  math, recents filter/dedupe/codec, and the embedded tutorial).
- `blood build griffel.main --release`: ok (C23 shim builds clean with
  `-Wall -Wextra`; added `pango-1.0` to the linked libraries).
- Xvfb smoke (`/tmp/ai-agent/griffel-ui/smoke_final.sh`,
  `G_DEBUG=fatal-criticals`): startup + CLI open, Ctrl+P preview toggle,
  Ctrl+, Preferences open/Escape, F11 twice, geometry written to
  `settings.conf`, recent entry written to `recently-used.xbel`, and clean
  Ctrl+Q exit all pass.
- Visual Xvfb checks (screenshots): compact header + centered adaptive column;
  inline preview rendering; raw-HTML security warning; Sepia scheme applied to
  chrome/editor/preview and persisted; populated Recents row with folder
  subtitle/remove; Tutorial loaded (toast + 309 words); Preferences layout;
  and the real Shortcuts and About windows (the latter two also driven through a
  standalone C harness that enumerates their toplevels).
- Known harness limit: the windowed (separate top-level) preview is created and
  its warning stack is wired, but modeless transient windows are not reliably
  raised/painted by this no-window-manager Xvfb setup, so its buttons were not
  click-verified live; scroll-sync pixel movement and drag-and-drop insertion
  are code/build-verified but not synthetic-input verified. WebKitGTK itself
  does not paint under `G_DEBUG=fatal-warnings` in this environment (upstream
  web-process warning), independent of the app.

## Remaining gaps (bounded, not claimed)

- **Multi-window**: Ctrl+N still resets the single window; there is no
  per-window document/state map, window routing, or `--new-window`. Geometry
  persistence is for the one window. The current pull-event/global-handle UI
  layer does not own multiple window contexts cleanly, so this was deliberately
  not half-built.
- **Auto-hide header/bottom bars** (`13-autohide.md`): the preference switch and
  reveal-on-typing/hover behavior are not implemented (the key is persisted by
  the settings module but no row is shown for a non-functional switch).
- **File-change monitor/infobar** for externally modified files is not wired.
- **Spell checking**: context-menu suggestions/language switcher and per-file
  language metadata (xattrs) are not implemented; only the default/first
  available language is used.
- **Statistics popover**: the Stats button still shows a toast; choosing the
  default statistic from a popover is not implemented (the setting key is
  documented but not surfaced).
- **Recovery review list** inside Preferences (Open/Discard per snapshot) and
  per-window multiple snapshots are not implemented.
- **Preview polish**: the old-frame crossfade-on-reload image freeze and the
  spinner page are not implemented (updates remain debounced HTML reloads);
  scroll sync is fraction-based and not line-accurate.
- **Drag and drop** handles the first/joined file list and URL text; rich text
  drops keep the text view default, and drops were not exercised with a real
  drag in Xvfb.

## Editor/document parity pass (second)

- **Spell context menu** (`shim/griffel_shim.c`, `main.blood`): right-click
  builds a reference-style extra menu on a `grctx` `GSimpleActionGroup` - up to
  six spelling suggestions (one user-action replacement), Add to Dictionary,
  Ignore Word, a Check Spelling toggle, and a Spelling Language submenu
  (System Default + every provider language, active code check-marked). The
  misspelled range comes from the libspelling tag, with a GTK word-boundary +
  direct `spelling_checker_check_word(word, -1)` fallback because the
  runtime-loaded adapter's own corrections `GMenuModel` stays empty under
  synthetic XTest input. Menu-driven language/enabled changes flow back to
  Blood through `notify::language` / `notify::enabled` events; a re-entrancy
  guard suppresses echoes for Blood-driven changes.
- **Per-file language metadata**: `gr_file_spell_language` /
  `gr_file_set_spell_language` use the reference GVFS key
  `metadata::griffel-spell-language` and additionally the
  `xattr::griffel-spell-language` (`user.` xattr via GIO) so the choice persists
  on systems without `gvfsd-metadata` (tmpfs/CI). The stored language is
  applied on open and recovery, and persisted on menu change and first Save.
- **File-change monitor**: `gr_file_watch` / `gr_file_unwatch` wrap
  `GFileMonitor` (`G_FILE_MONITOR_WATCH_MOVES`) with a 250 ms coalesce timer;
  `ATTRIBUTE_CHANGED` events (our own xattr writes) are ignored. Saves cancel
  the monitor around the atomic write and re-arm it afterwards. External
  changes reveal a warning bar with Reload / Dismiss; snapshot autosave is
  paused while the bar is up (matching the reference).
- **Multiple snapshots + review list**: snapshots use unique sortable ids
  `snap-YYYYMMDD-HHMMSS-xxxxxxxx`; several crashed sessions accumulate on disk.
  Pure list / load-by-id / discard helpers live in `recovery.blood` (with
  tests), and the new **Recovery & Snapshots** dialog (headerbar **Recoveries**
  button or `Ctrl+,`) lists every snapshot with title/preview and per-row
  **Open** / **Discard**, plus a **List at startup** switch persisted in
  `$XDG_CONFIG_HOME/griffel-blood/settings.conf`. Startup restores the newest
  snapshot unless that preference is on; the legacy fixed `session.md` is
  listed transparently as one entry.
- **Debounced highlighting/stats**: full-document markup scan is coalesced
  140 ms after the last edit and the word/character stats 60 ms (the reference
  uses 150/50 ms debounce) instead of rescanning per keystroke. This is
  main-loop cooperative async, not a worker thread.
- **Keys**: `F8` toggles Code Mode and `Ctrl+,` opens the Recovery/Preferences
  list; `Escape` also closes the recovery dialog.

## Verification

- `blood check`: ok
- `blood lint`: only `advice`-level `needless_clone` / `unused_needs` notes in
  the same style as the pre-existing code; no errors.
- `blood test --release`: 56/56 pass (pure tests for editing, formatting,
  search, stats, highlighting, recovery incl. multi-snapshot list/discard,
  preferences parsing, export, files, preview, modes).
- `blood build griffel.main --release`: ok
- Xvfb + private D-Bus smoke (`G_DEBUG=fatal-criticals`), captured with
  screenshots and on-disk evidence: startup + CLI open, spell underlines,
  right-click suggestion menu (six items), clicking a suggestion replaces the
  word and `Ctrl+S` writes it to disk, the language submenu pick writes
  `user.griffel-spell-language="en_US-large"` to the file xattr, an external
  append raises the file-changed bar (Reload/Dismiss), the Recovery dialog
  renders both seeded snapshots with Open/Discard and the preference switch,
  and the stats label updates through the debounce (47 -> 48 chars).
- Follow-up host-session Xvfb run (temporary unique app id, reverted before
  commit) click-verified the remaining dialogs: **Discard** on the Beta row
  removed its snapshot files (directory listing before/after), **Open** on the
  Alpha row loaded `Old recovered alpha line` into the editor with the recovery
  banner and recomputed stats, the **Code** header button rendered the 1-6
  gutter line numbers, and `Ctrl+,` reopened the Recovery list. The file
  monitor's external-change bar was reproduced from a real append; the bar's
  own Reload/Dismiss synthetic clicks were unreliable under XTest/Revealer
  geometry in this environment, so those two buttons are reported as
  render + handler-inspection verified (Reload calls the smoke-proven
  `open_path`). The `F8` key shares the Code action handler but its synthetic
  key delivery was not separately captured.
- Earlier pass: formatting shortcuts, list continuation, heading, preview
  toggle, autosave snapshot, unsaved-changes dialog + Escape, F7 and F11 ran
  without app warnings/crashes. Preview visual render was verified with
  `G_DEBUG=fatal-criticals`; WebKitGTK itself does not paint in this Xvfb
  environment with `fatal-warnings` (upstream web-process warning).
- Repeated isolated `dbus-run-session` smoke runs later hit
  `xdg-desktop-portal` / `org.freedesktop.secrets` 120 s activation timeouts
  under host memory pressure, which delayed window mapping; the successful
  follow-up run used the host session bus with a unique app id and Xvfb
  `:94-:98`.

## Remaining gaps (bounded, not claimed)

- Windows/documents: `Ctrl+N` resets the single window rather than opening a
  second window/tab; no multi-window state, window geometry/fullscreen
  persistence, recents popover, built-in tutorial, full Preferences dialog
  (only the recovery review list + its switch), keyboard-shortcuts window, or
  About dialog.
- Editing: drag-and-drop of files/images/URLs, adaptive font sizing / centered
  66-character column margins, and true worker-thread highlighting/stats with
  the incremental line cache are not ported (current scans are debounced on the
  main loop).
- Spell: the context menu has no Peek item; Add/Ignore live in the runtime
  provider and are not persisted to a personal dictionary file by the app.
- Preview/export: bidirectional scroll sync, preview context-menu trimming,
  animated transitions, and windowed raw-HTML warning buttons (windowed asks
  fall back to restricted rendering) remain.
- Appearance: color-scheme selector (light/sepia/dark/system) and sepia theme
  are not wired; editor tags keep fixed light colors.
- Peek popover (`Ctrl+click` markdown construct preview) is not ported.
