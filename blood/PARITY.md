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

## Verification

- `blood check`: ok
- `blood test --release`: 51/51 pass (pure tests for editing, formatting,
  search, stats, highlighting, recovery, export, files, preview, modes)
- `blood build griffel.main --release`: ok
- Xvfb smoke with `G_DEBUG=fatal-criticals,fatal-warnings`: startup, CLI open,
  formatting shortcuts, list continuation, heading, preview toggle, autosave
  snapshot, unsaved-changes dialog + Escape cancel, F7 and F11 all run without
  app warnings or crashes.
- Preview visual render (screenshot shows rendered Hello/bold text) was verified
  with `G_DEBUG=fatal-criticals`; WebKitGTK itself does not paint in this Xvfb
  environment when `G_DEBUG=fatal-warnings` is set (upstream web process
  warning), which is independent of the app.

## Remaining gaps (bounded, not claimed)

- Spell checking: context-menu suggestions/language switcher and per-file
  language metadata (xattrs) are not implemented; only the default/first
  available language is used.
- Windows/documents: Ctrl+N resets the current window rather than creating a
  second window; no multi-window state, window geometry/fullscreen persistence,
  recents popover, built-in tutorial, preferences dialog, keyboard shortcuts
  window, About dialog, or file-change monitor.
- Editing: drag-and-drop of files/images/URLs, adaptive font sizing/centered
  66-character column margins, and asynchronous/background highlighting and
  stats are not implemented.
- Preview/export: bidirectional scroll sync, preview context-menu trimming,
  animated transitions, and windowed raw-HTML warning buttons (windowed asks
  fall back to restricted rendering) remain.
- Appearance: color-scheme selector (light/sepia/dark/system) and sepia theme
  are not wired; editor tags keep fixed light colors.
- Recovery: Preferences recovery review list (Open/Discard) and per-window
  multiple snapshots are not implemented.
