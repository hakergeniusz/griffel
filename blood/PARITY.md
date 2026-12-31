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
