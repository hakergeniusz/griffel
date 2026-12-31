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

## Window/document lifecycle pass (third)

Closes the multi-window, auto-hide bars, statistics popover and per-window
snapshot gaps from the previous notes.

- **Real multi-window routing** (`main.blood`, `shim.blood`, `shim/griffel_shim.c`):
  every window is an independent `(Handles, AppState)` entry with a stable
  window context id. Shim events carry the owning context (derived from the
  widget tree / buffer / aux dialog / file monitor) in the event payload and
  Blood routes them to that window only. `Ctrl+N`, the headerbar New button
  and the desktop activation path open a new window (`create_window` +
  `add_window`); remote second launches forward files through
  `GApplication` `HANDLES_OPEN` and open a new window for `--new-window`/plain
  activation. `--new-window`/`-w` is accepted on cold startup; CLI file
  arguments and open-dialog/recents paths use application-level routing
  (focus an existing window showing the file, else reuse an empty unmodified
  window, else open a new window).
- **Per-window state/lifecycle**: each window has its own document, dirty
  state, preview, search bar, modes, dialogs, file monitor (`GFileMonitor`
  table keyed by window context), snapshot id and geometry tracking.
  `Ctrl+W` closes only the focused window through its own unsaved guard;
  `Ctrl+Q` runs every window through its close guard and exits when all close.
  Window geometry/maximized/fullscreen are persisted per window on change and
  force-written on close, merging the shared preference file so one window's
  write does not clobber another's settings. Shared preference changes
  (scheme, spellcheck, sync-scroll, input format, security, large text, column
  width, auto-hide, default statistic) broadcast to all open windows.
- **Recovery snapshots**: each window owns a unique `snap-...` id; save,
  open-replacement, new-document reset, tutorial open, and window close delete
  only that window's snapshot. Startup restores every pending snapshot (newest
  first) into the empty initial window and new windows when more exist, unless
  "List at startup" is enabled. Opening a snapshot from the review dialog
  replaces the window's old snapshot cleanly.
- **Auto-hide bars** (`13-autohide.md`): headerbar and bottom clusters are
  wrapped in 450 ms crossfade revealers; typing hides them when the
  `autohide-headerbar` preference is on, the window is wide (>= 500 px), and
  no search bar / file-changed infobar / recovery banner is visible. They
  reveal on pointer motion near the top edge, editor focus loss, save start,
  search/file-changed/recovery visibility, and fullscreen exit. The bottom
  clusters float in a `GtkOverlay` as separate toolbar-left and stats-right
  pieces so the empty middle area is click-through. The Preferences dialog now
  exposes the auto-hide switch (and `Ctrl+,` opens Preferences per
  `04-keyboard-shortcuts.md`, with Recoveries available from the header button
  and File menu).
- **Statistics popover** (`05-statistics.md`): the bottom-right button shows
  the selected default statistic (`characters`/`words`/`tokens`/`sentences`/
  `paragraphs`/`read_time`), switches to `X of Y <Name>` while a selection is
  active, and opens an upward popover listing all six statistics. Choosing one
  persists `default-statistic` and broadcasts the new label/marker to all
  windows; the old Stats toast is removed (the main-menu Statistics entry
  opens the same popover). The statistics label updates on edits and cursor /
  selection changes.
- **Preferences**: added persisted `autohide-headerbar` (default true) and
  `default-statistic` (default `words`) keys with validation/serialization and
  tests.

### Verification (third pass)

- `blood check`: ok.
- `blood lint`: only pre-existing advice/warnings plus one advice-level
  `bool_param_flag` on the pure auto-hide predicate; no errors.
- `blood test --release`: **72/72 pass** (new assertions cover the
  auto-hide and default-statistic preference keys plus the pure auto-hide
  predicate alongside the existing suite).
- `blood build griffel.main --release`: ok.
- Xvfb + private HOME / `GDK_BACKEND=x11` (`WAYLAND_DISPLAY` and
  `WAYLAND_SOCKET` unset) smoke runs with `G_DEBUG=fatal-criticals` and
  `GRIFFEL_DISABLE_SPELLCHECK=1`:
  - Two CLI files routed into two independent windows; typing in each dirtied
    only its own title; after ~6.5 s both windows had distinct snapshots;
    saving window A removed A's snapshot, closing A cleanly left B alive;
    closing dirty B through the unsaved dialog's Discard removed B's snapshot
    and exited the app.
  - Remote `griffel second.md` forwarded through `GApplication` into a second
    window (no stray empty window); remote `--new-window` opened one `New File`
    window; clean `Ctrl+Q` closed all three windows and exited.
  - Fresh state with two named snapshots opened two windows (`alpha.md` and
    `beta.md`, both dirty with recovery banners); closing each via Discard
    deleted only its snapshot and exited after the last window.
  - Auto-hide screenshot: header and bottom bars hidden after typing, both
    revealed after pointer move to the top edge; with
    `autohide-headerbar=false` the bars stayed visible while typing.
  - Stats popover screenshot showed the six choices with the current selection
    marked; choosing Read Time wrote `default-statistic=read_time` and changed
    the button label to `0:00:00 Read Time`; selecting all text showed
    `5 of 5 Words`.
  - Preferences window (`Ctrl+,`) showed the Auto-hide header and bottom bars
    switch; resized window saved/restored `window-width`/`window-height` in
    `settings.conf`.

### Remaining gaps (bounded, not claimed in this pass)

- Bottom toolbar expand/collapse toggle (section 3 of `13-autohide.md`) and
  the narrow-layout abbreviated statistics label are not implemented; the
  formatting toolbar row remains expanded whenever the bars are visible.
- Geometry is stored in the existing shared settings keys (last changed
  window wins, merged safely); per-window layouts beyond the restored
  width/height/maximized/fullscreen defaults are not stored separately.
- Earlier listed gaps outside this pass (spell personal dictionary, preview
  crossfade/spinner line-accurate sync, rich-text drag-and-drop, Peek) remain
  as noted above.

## Polish parity pass (third)

- **Peek popovers** (`peek.blood`, `main.blood`, `shim/griffel_shim.c`):
  - The editor context menu now always includes a **Peek** item (installed even
    when libspelling is unavailable) and Ctrl+click with no selection opens
    the same popover at the pointer. `detect` matches constructs in the
    spec's priority order: math (`$…$` / `$$…$$`, escaped dollars ignored),
    images `![alt](path)`, links `[label](url)` and `<url>` autolinks,
    footnotes `[^id]`, then the word under the cursor.
  - The ~400x300 popover has blank / delayed spinner / error / content pages,
    anchors to the cursor rectangle, and detaches on close. Math renders
    through local `latex` + `dvipng` (missing toolchain and invalid formulas
    show the spec error strings); images resolve relative to the document
    folder with percent-decoding and show "Image not found" when missing;
    links load in a 0.5-zoom WebKit view; footnotes show the de-indented
    definition text or the no-matching-footnote message.
  - Dictionary lookup uses the DICT protocol (`dict.org:2626`, WordNet) on a
    detached pthread so the UI stays responsive; the response parser
    (word-class headings + numbered senses) is pure and unit-tested. Offline
    / unreachable lookups show the "Not found (the dictionary service is
    unreachable)." page, and a clean 552 shows "No entry for “word”.".
  - Tests: 9 pure tests for math/image/link/autolink/footnote/word detection
    (including multi-byte offsets, escaped dollars and image-vs-link
    priority), footnote continuation lines, and DICT response parsing.
- **Spell menu persistence**: Add to Dictionary goes through libspelling ->
  `enchant_dict_add`, which writes the user's personal dictionary at
  `$XDG_CONFIG_HOME/enchant/<language>.dic` (verified live:
  `en_US.dic` contained the added word). Ignore Word uses
  `enchant_dict_add_to_session`, matching the platform spell-checker
  convention (session-only; nothing written to disk). Both actions refresh
  adapter corrections and redraw immediately. The reference Rust build uses
  zspell and exposes no Add/Ignore actions/personal-dictionary writer, so
  the persistence location follows the runtime libspelling/enchant backend
  used by this port.
- **Preview polish** (`main.blood`, `preview.blood`, `shim/griffel_shim.c`):
  - Added real spinner ("Rendering preview…") pages to both the inline and
    windowed preview stacks and active-load gating (`SLOT_PREVIEW_LOADED`):
    the first render shows the spinner until WebKit finishes loading, later
    reloads keep the previous rendered frame visible as a frozen `GtkPicture`
    captured with `webkit_web_view_get_snapshot`, then crossfade to the new
    web view on load-finished.
  - Fixed the preview map guard to test the stack holder rather than the web
    view (the web view is intentionally hidden behind spinner/freeze/warning
    pages while loading). Windowed "Load Restricted" / "Load Unrestricted"
    buttons now work live: clicking Load Restricted rendered the raw HTML
    document as escaped text and replaced the warning page with the preview.
  - Restricted Pandoc conversion now uses
    `markdown-raw_html-native_divs-native_spans-raw_attribute`, so raw HTML
    blocks really render as plain text instead of leaking through Pandoc's
    native div/span parsing (verified with a raw `<div style=...>` document).
  - Scroll sync is line-based rather than fractional:
    - Fallback preview HTML annotates block elements with
      `data-sourcepos="N:1-N:1"`; the injected reporter maps the viewport to
      a source line (interpolating inside a block) and maps an editor line
      back to the matching block position. Preview pages also carry
      `data-total-lines`.
    - Editor -> preview sends the editor's top visible line and the buffer
      line count (`gr_view_top_line`, `gr_web_scroll_to_line`); preview ->
      editor maps the reported source line/max back to an editor line and
      scrolls that line to the top (`gr_scroll_to_line`). Programmatic scroll
      echoes are adopted so sync stays stable. When Pandoc output has no
      sourcepos anchors (Pandoc 3 has no `--sourcepos`), the reporter falls
      back to the proportional line/total mapping instead of raw pixel
      fraction.
- **Incremental line cache** (`highlight.blood`, `stats.blood`):
  - Highlighting and statistics now maintain per-line caches keyed by a
    content hash plus carried block state (front matter, fence marker/run,
    previous-blank/setext, code mode for highlighting; fence + paragraph
    state for stats). Normal same-line-count edits update only changed lines
    in place; code-mode toggles/state propagation invalidate the needed
    lines; line-count changes rebuild. Highlighting re-tags only changed
    line ranges (`gr_buffer_clear_markup_line`/`gr_buffer_apply_tag_line`)
    and setext headings retag the previous line; stats reuse cached per-line
    counts and re-sum only when lines change. Parity is unit-tested against
    the full `scan` and `compute` implementations.
  - Debounce remains 140 ms for highlighting and 60 ms for stats (reference
    150/50 ms).

## Verification (third pass)

- `blood check`: ok.
- `blood test --release`: **86/86 pass** (67 previous + 19 new pure tests:
  11 peek/dictionary/footnote, 3 highlight cache, 2 stats cache, 1 fallback
  sourcepos anchors, plus additional Pandoc restricted assertions).
- `blood build griffel.main --release`: ok (C23 shim linked with `-pthread`).
- Live Xvfb smoke (`G_DEBUG=fatal-criticals`, private HOME/XDG dirs, no
  Wayland env): peek via context-menu "Peek" item on `$e=mc^2$` rendered the
  formula image; Ctrl+click on `[^1]` showed the footnote title `^1` and
  body; Ctrl+click on an image showed the image page; Ctrl+click on a word
  showed the delayed spinner then the graceful offline dictionary error;
  right-click suggestions menu included Add to Dictionary / Ignore Word /
  Check Spelling / Spelling Language / Peek; Add to Dictionary wrote `Helo`
  to `$XDG_CONFIG_HOME/enchant/en_US.dic`; Ctrl+P preview rendered via
  Pandoc; editing while preview was open reloaded through the freeze/spinner
  path and showed the new text without blanking; stats updated through the
  incremental cache (`13 words · 75 characters` -> `14 words · 76
  characters`).
- Windowed preview Xvfb smoke with a raw-HTML document and
  `preview-mode=windowed`, `preview-active=true`: raising the auxiliary
  window showed the raw-HTML security page with both buttons; clicking
  **Load Restricted** switched to the preview showing the raw HTML as
  literal text (not rendered HTML) with no criticals/crash. The harness
  still needs `windowraise` because the no-WM Xvfb stack order leaves the
  modeless auxiliary window behind the main window initially.

## Worker-thread scanning pass (`feat/griffel-worker-parity`)

- **Persistent scan workers** (`scans.blood`, `main.blood`, `shim.blood`,
  `shim/griffel_shim.c`): highlighting and statistics now run on two
  long-lived `std.tasks.PoolTasks` worker tasks (one per scan kind) over
  unbounded `std.sync.Channel` job/result queues created for the whole
  application event loop. Each job carries the window context, a per-window
  generation, the document text, code mode/selection, and the incremental
  `HighlightCache`/`StatsCache` (moved out with `std.mem.replace`, never
  cloned on the main thread). The worker returns the updated cache plus
  changed line ranges/totals; the main loop only marshals text and applies
  returned line tags/labels. Results wake the blocking GLib pull loop through
  a thread-safe `EV_WAKE` (`gr_scan_wake`), and debounce requests schedule a
  GLib one-shot wake (`gr_wake_after_ms`).
- **Stale-result rejection and ordering**: every edit/code-mode/open/status
  request bumps the window's scan version; `drain_scan_results` checks
  `scan_result_is_current` before applying tags or the stats label. Stale
  results still hand back their incremental cache (which is valid for the
  older text and is revalidated per-line by hash/state on the next scan),
  are dropped without touching UI, and leave the window dirty for the latest
  generation. Per-window single-flight dispatch (`hl_inflight`/
  `stats_inflight`) coalesces rapid edits, bounds queued work, and preserves
  result order per window and FIFO worker order.
- **Debounce/timing**: editing coalesces highlights at 140 ms and stats at
  60 ms (reference 150/50 ms), now with an explicit main-context wake at the
  due time instead of relying on incidental GTK timers. Selection/cursor
  changes still refresh the `X of Y` label through the stats worker; the
  selection slice is computed on the worker. `buffer_sel` no longer copies
  the whole document on every cursor event (uses GTK's char count).
- **Safe shutdown**: after the last window closes, the main loop closes the
  job channels, joins both worker tasks, closes/drains both result channels
  and consumes all four linear `Channel` handles before `app_release`.
- **Tests**: `scans.blood` adds 3 pure/native tests (total **89/89**):
  debounce/dispatch gating, highlight worker FIFO order + incremental cache
  reuse/parity + stale generation check, and stats worker cache/selection +
  stale result rejection + cross-window order.
- **Verification**: `blood check`: ok. `blood test --release`: **89/89
  pass** (86 previous + 3 new). `blood build griffel.main --release`: ok
  (C23 shim clean with `-Wall -Wextra`). `blood lint` reports only
  pre-existing advice/warnings in untouched code (needless clones, unused
  `needs`, existing public-API notes); no errors and no new warnings in the
  changed files. Live Xvfb + private D-Bus smoke (`G_DEBUG=fatal-criticals`,
  `GRIFFEL_DISABLE_SPELLCHECK=1`, `GDK_BACKEND=x11`, Wayland env unset,
  private `HOME`/`XDG_*` dirs): opened an 812 KB / 6000-line Markdown
  document, verified highlighting spans rendered and the stats label updated
  through the worker to `100,805 Words`, edited 12 chars plus 6
  Return/BackSpace cycles, saved (`Ctrl+S` saved all edits), and exited
  cleanly (`Ctrl+Q`, rc 0, no criticals/crash). Per-thread CPU (`/proc`):
  idle 1 s main 10 ms / worker 0 ms; 12-char typing (160 ms gaps) main
  1730 ms / worker 70 ms; 6 Return/BackSpace cycles forcing full
  incremental-cache rebuilds main 2760 ms / worker **1800 ms** (the scan
  work now executes on the pool threads rather than the main loop; main CPU
  includes GTK editing/text marshalling, wall overhead over scripted sleeps
  was ~0.3 s for 12 edits).

## Remaining gaps after worker pass

- Pandoc preview conversion remains the other heavy main-loop call.
- Multi-window shared scan workers serialize CPU scans app-wide (one worker
  per scan kind); a long scan in one window can delay another window's scan
  by its duration, though each window's stale results are rejected.
- **Pandoc line anchors**: exact sourcepos-based line sync is available for
  the built-in fallback renderer; Pandoc 3 has no `--sourcepos` flag, so
  Pandoc-rendered pages use line/total proportional mapping.
- Reference code remains zspell-based with no personal dictionary writer;
  this port persists Add entries via the platform enchant backend and keeps
  Ignore session-only.
- Previously noted gaps owned by sibling passes remain (multi-window, bar
  auto-hide, statistics popover, remote-file metadata limits, etc.).

## Toolbar/DnD/UI audit pass (fourth)

- **Bottom toolbar toggle + persistence** (`02-ui-layout.md` §5,
  `13-autohide.md` §3): the formatting row now starts collapsed by default
  (`toolbar-visible` = false), lives inside a 250 ms slide-left revealer
  wrapped in a horizontal scroller, and has a trailing chevron toggle that
  flips `pan-end`/`pan-start`, updates its tooltip, shows the active state,
  and persists `toolbar-visible` (merged/broadcast across windows). The
  toggle remains visible at the left edge when the row is collapsed; hidden
  Revealer children are unmapped after the slide so GTK does not keep their
  natural width (which had also inflated window minimum widths).
- **Narrow / compact layout** (`02-ui-layout.md` §1/§5,
  `05-statistics.md` §3): below 500 px the header switches to the compact
  variant (New, Open, preview toggle, main menu; Save/Save As/exports move
  into the main menu, Layout and Find hide), preview is forced full-width,
  and auto-hide is disabled. Below 420 px the toolbar switches to the
  compact scrollable variant (extra buttons hidden, toggle hidden, row
  shown) and the stats button uses the abbreviated label (`5 w`, `50/250 w`,
  bare `H:MM:SS` for read time). Pure layout/stats-label helpers are tested.
- **Header/menu/dialog audit**: header now has icon New/Open buttons, a
  Save split button whose attached menu holds Save As/PDF/HTML/ODT/Advanced/
  Copy HTML, a layout icon button with a check-marked modes popover, a Find
  icon toggle, a main-menu icon, and a fullscreen-only exit button; the
  title carries the folder subtitle and path tooltip. Added the missing
  main-menu Open/Save/export items, tooltips on toolbar buttons, a 4x6 table
  size picker (was 5x5; reference max is 4x6), and shortcuts-window entries
  for Heading 4, Ctrl+N labeled New window, and F8 Code Mode. Recovery and
  auto-hide preference changes now write the shared `griffel/settings.conf`.
- **Settings / geometry keys** (`05-file-formats-and-persistence.md` §2):
  corrected the default window height (600, was 720), default preview mode
  (full-width, was half-width, including the parse fallback), and persisted
  the previously missing `toolbar-visible`, `hemingway-mode`,
  `code-mode`, `recovery-in-preferences` and `hemingway-toast-count` keys
  alongside the shared geometry keys (`window-width`/`-height`/`-maximized`/
  `-fullscreen`). Hemingway/Code Mode now restore at startup and broadcast
  immediately to open windows; the Hemingway toast counter persists across
  restarts.
- **Drag and drop** (`03-behavior/01-editing.md` §3, acceptance A7):
  dropped images/links now use the full URL-unquoted file name (including
  extension) rather than the image caption stem, detect images through GIO
  `standard::content-type` with an extension fallback, handle remote URLs
  delivered in a `GdkFileList`, trim URL string drops, and select the
  inserted label so typing replaces it. Pure markup helpers cover relative
  vs absolute paths, spaces/unicode and percent-encoding.
- **Preview / Peek / Spell polish** (`03-behavior/03-live-preview.md`,
  `11-inline-previews.md`, edge cases §3):
  - Preview conversion now uses the selected `input-format` flavor and shows
    the native "Conversion failed" error page when Pandoc is missing or
    fails (instead of silently substituting the fallback renderer); the
    documented fallback renderer and its tests remain available for export.
  - Fixed the merged `SLOT_PREVIEW_LOADED` mismatch (Blood 65 vs shim 67) and
    restored owning-window context on load-finished, popover-closed and Peek
    (context-menu/Ctrl+click) event emission, so preview frames actually
    advance and Peek menus/popovers route to the right window.
  - Full-width preview keeps both Paned children mapped and collapses the
    editor via paned position 0, avoiding a GtkPaned zero-width measure
    warning; a coalesced 50 ms frame tick pumps the Blood loop when idle or
    unfocused so debounced stats/preview, geometry saves, autosave and
    toast timeouts run reliably.
  - Fixed `AdwToast` timeout units (Blood passes milliseconds, libadwaita
    takes seconds), so toasts dismiss after ~2-4 s instead of hanging.
  - Peek spinner is the plain spinner page (no "Rendering preview…" label),
    and the spell context menu places Spelling Language before Check
    Spelling, matching the reference order.

## Verification (fourth pass)

- `blood check`: ok.
- `blood test --release`: **89/89 pass** (86 previous + 3 new pure tests for
  compact/narrow preference helpers, compact statistics labels, and DnD
  markup/label helpers, plus preview input-format mapping assertions).
- `blood build griffel.main --release`: ok.
- `blood lint`: only pre-existing advice/warnings (`needless_clone`,
  `redundant_self_copy`); no errors.
- Xvfb smoke (private HOME/XDG, `G_DEBUG=fatal-criticals`,
  `GRIFFEL_DISABLE_SPELLCHECK=1`, `GDK_BACKEND=x11`, Wayland variables
  unset, screenshots inspected): toolbar hidden by default with chevron at
  bottom-left; click expands row with trailing chevron and writes
  `toolbar-visible=true`; collapse hides row again; 480 px narrow compact
  header; 400 px compact toolbar + abbreviated stats; restart restores
  expanded toolbar and saved geometry (890x610 from a 900x620 request);
  Ctrl+T writes and clears `hemingway-mode`; Ctrl+P renders the Pandoc
  preview in full-width mode and toggles back cleanly; no GTK warnings.

## Remaining gaps after fourth pass

- Preview conversion still runs synchronously on the main loop (Pandoc
  completion, no background conversion thread/cancellation), and the
  built-in fallback renderer is no longer used for preview errors (only for
  export/HTML helper paths).
- Compact toolbar scrolls with a horizontal scroller rather than a bespoke
  compact icon set; the chevron is hidden and the row is shown in compact
  mode as specified, but the scroll affordance is subtle under overlay
  scrollbars.
- Reference tab bar/multi-tab-per-window remains unported; this port keeps
  its per-window single-document model (multi-window parity).
- True worker-thread highlighting/stats remains owned by the sibling
  worker-parity pass and was intentionally left untouched.
## Feature/behavior audit pass (`feat/griffel-feature-audit-parity`)

Fresh audit of menus, document actions, export options, preferences,
recovery/recents/tutorial, shortcuts, search/replace, Focus/Hemingway, spelling
and preview security against the reference docs/source, excluding the worker
internals and the bottom-toolbar collapse/DnD owned by the sibling pass.

- **Input format is now wired through conversion** (`preview.blood`,
  `export.blood`, `main.blood`): the Preferences flavor (`markdown`,
  `commonmark`, `gfm`, `markdown_mmd`, `markdown_strict`) selects Pandoc's
  `--from` for preview, quick/advanced exports and Copy HTML; restricted
  renders append the raw-HTML-disabling extension set.
- **Document encoding** (`encoding.blood`, `files.blood`, `main.blood`):
  loading tries UTF-8 (stripping a UTF-8 BOM), then UTF-16 LE/BE BOMs, then
  a Windows-1252/Latin-1 fallback; saving writes the original encoding and
  falls back to UTF-8 (updating the stored label) when a character is not
  representable. Binary NUL bytes and malformed/truncated UTF-16 are rejected
  with the open-error dialog; CRLF is preserved. Pure round-trip tests cover
  UTF-8/BOM, CP1252 (incl. smart quotes/euro), UTF-16 surrogate pairs and
  fallbacks.
- **Export** (`export.blood`, `main.blood`): full 19-format option-visibility
  matrix and remaining options (relative->absolute path rewriting, number
  sections, A4/Letter page size, 4:3/16:9 slide size, self-contained HTML,
  syntax-highlight enable + seven styles, incremental bullets). The advanced
  dialog is a two-pane modal (format list + per-format options pane) with
  Export/Cancel and a missing-TeX warning page with copy-install-command;
  quick HTML captures the active scheme stylesheet; PDF/ODT/DOCX use the
  bundled Typst template/reference documents when the resource directory is
  present; reveal.js exports copy the bundled library beside the HTML; the
  Save button is now a split button whose attached menu starts with Save As,
  quick exports, Advanced Export and Copy HTML.
- **Preferences / modes** (`prefs.blood`, `main.blood`, `shim.blood`,
  `griffel_shim.c`): persisted `hemingway-mode`, `hemingway-toast-count` and
  `autosave-period` keys (autosave loop uses the period), defaults corrected
  to 600 px window height and full-width preview; Hemingway state and blocked
  toast count survive sessions and broadcast globally; blocked-deletion toast
  has a Learn More action opening the Hemingway help dialog; Focus Mode
  margins follow half the editor viewport; Preferences shows input-format and
  preview-security descriptions plus per-flavor help buttons; Escape closes
  Preferences.
- **Search/replace** (`search.blood`, `main.blood`): regex replacements expand
  `$1`/`${1}`/`${name}`/`$$` and `\1`/`\n`/`\t`/`\\` backreferences for both
  Replace and Replace All (literal searches stay verbatim); no-match state is
  shown on the find entry; toggling replace mode activates find.
- **Preview/document chrome** (`preview.blood`, `main.blood`,
  `griffel_shim.c`): a file's explicitly chosen/decided security level is
  retained across preview toggles until another file is loaded; the separate
  preview window title now tracks the main title including the dirty marker;
  the headerbar shows the document folder subtitle and full-path tooltip;
  preview navigation to http/https/ftp/mailto opens the external browser and
  is denied in the web view; developer extras are disabled.
- **Tutorial and help** (`tutorial.blood`, `main.blood`): the tutorial now
  includes live examples of all documented constructs (fenced code, link,
  image, table, math, footnote), recents/export/shortcuts pointers, and opens
  through application routing into an empty or new window (never deduped,
  never replaces a non-empty document, never added to recents). About gained
  release notes, Donate/Translate links and a problem-details expander with
  version/settings diagnostics; the shortcuts window lists F8 Code Mode and
  Ctrl+4.

### Verification (feature audit pass)

- `blood check`: ok.
- `blood test --release`: **99/99 pass** (previous 89 + 10 new pure/native
  tests: regex backreference expansion, preference keys/debug info, preview
  flavor/title/default layout, export option-matrix args/relative-path
  rewrite/TeX guidance, encoding UTF-8/CP1252/UTF-16 round-trips and invalid
  input, expanded tutorial).
- `blood lint`: no errors; remaining warnings/advice are the pre-existing
  needless-clone/unwired-export style items plus unwired compatibility wrappers
  kept for tests.
- `blood build griffel.main --release`: ok.
- Safe Xvfb smoke (`/tmp/ai-agent/griffel-feature-audit-parity/smoke.sh`,
  private `DISPLAY=:97`, `GDK_BACKEND=x11`, `WAYLAND_DISPLAY`/`WAYLAND_SOCKET`
  unset, private HOME/XDG dirs, `dbus-run-session`, `GTK_A11Y=none`,
  `G_DEBUG=fatal-criticals`, one window, trap-cleaned): opened a CP1252
  `note.md`, saved via Ctrl+S and verified the file stayed byte-identical
  `b'h\xe9llo world\n'` (encoding preserved); Ctrl+T wrote
  `hemingway-mode=true`, typed `XY`, BackSpace was blocked (file saved as
  `b'h\xe9llo world\nXY'`, `hemingway-toast-count=1`), Ctrl+T wrote
  `hemingway-mode=false`; Ctrl+D twice (Focus) and Ctrl+F/Esc (search) ran
  cleanly; Ctrl+, opened the Preferences window and Escape closed it; Ctrl+Q
  exited 0 with no app criticals/crash.

### Remaining gaps after feature audit pass

- Save progress bar and session-logout inhibition while dirty are still not
  implemented; saves are synchronous atomic writes.
- Open/save dialogs still use the platform defaults without explicit
  Markdown/plain-text filter lists.
- Full charset auto-detection (chardetng-style CJK/SJI/KOI8 families) is not
  ported; the fallback covers UTF-8/UTF-16 BOMs and Windows-1252/Latin-1.
- Reveal.js export saves the HTML via the normal file dialog and copies the
  library next to it rather than using a folder chooser; DZSlides still uses
  the generic HTML5 target instead of fetching pandoc's dzslides template.
- Literal (non-regex) case-insensitive search remains ASCII-case-insensitive;
  regex case-insensitive matching uses the regex engine.
- Narrow-header compact variant, bottom-toolbar expand/collapse and rich-text
  DnD remain owned by sibling pass; preview conversion still runs on the main
  loop rather than a cancellable background conversion.
## Visual/accessibility parity pass (`feat/griffel-visual-a11y-parity`)

Audited the current Blood build against the installed reference binary
(`/var/lib/flatpak/app/io.github.hakergeniusz.Griffel/.../files/bin/griffel`)
and `docs/02-ui-layout.md`, `03/05-statistics.md`, `03/09-appearance.md`,
`03/16-preview-presentation.md`, `03/17-accessibility.md`, and
`04-keyboard-shortcuts.md`, using isolated private Xvfb displays with
`GDK_BACKEND=x11`, `WAYLAND_DISPLAY`/`WAYLAND_SOCKET` unset, private
`HOME`/`XDG_*` dirs, and `GSK_RENDERER=cairo`.

### Closed mismatches

- **Default window geometry/layout** (`prefs.blood`, `preview.blood`):
  restored the reference defaults `window-height=600` (was 720) and
  `preview-mode=full-width` (was half-width); `parse_preview_mode` fallback
  now matches full-width. The main window now opens at the reference
  1000×600 footprint.
- **Headerbar** (`main.blood`, `shim.blood`, `griffel_shim.c`): replaced the
  wide text-button row with the reference compact GNOME header — icon New /
  Open / layout / Find / Preview / Recoveries buttons, a Save split button
  with the export popover, icon-only main menu — and a centered title with
  the document path subtitle (`doc.md`, no ` — Griffel` suffix) plus path
  tooltip. Every icon-only control has an explicit tooltip and accessible
  label (`GTK_ACCESSIBLE_PROPERTY_LABEL`). The noisy “Opened” toast on file
  load was removed to match the reference.
- **Search bar** (`main.blood`, `griffel_shim.c`): uses `GtkSearchEntry`
  (search icon, clear button, searchbox role) for Find and Recents search;
  icon buttons for previous/next/replace-toggle/close with tooltips and
  labels; palette-driven rounded `.gr-search-card` styling.
- **Statistics popover** (`main.blood`, `shim.blood`): arrow removed,
  end-aligned upward popover with flat menu-item rows and a `✓` selected
  marker (accessible name marks the selected row); the button exposes its
  current label and a Statistics tooltip/description.
- **WCAG-AA palettes and preview stylesheet** (`appearance.blood`,
  `preview.blood`): body, muted/dim, accent, code tokens, comments, search
  match, selection and mark pairs now all pass ≥ 4.5:1 in light, sepia and
  dark (verified with a contrast script; tuned light comment/number and
  sepia muted/string/number tokens). Preview CSS now mirrors the reference
  `styles/base.css`: 42em reading measure, heading hierarchy, block quotes,
  monospace tinted code blocks with horizontal scroll (no forced wrap),
  bordered tables with distinct header row, figures/captions, task-list
  checkboxes, horizontal rules, footnotes, mark/del, and the dark
  syntax-highlight span variant. HTML export (`preview_page`) uses the same
  stylesheet; sepia chrome includes `actionbar`.
- **Preview first-render/reload** (`main.blood`): fixed the stuck
  “Rendering preview…” spinner — WebKitGTK defers loading when the web view
  is hidden behind the spinner stack page; the web page is now exposed right
  after `load_html` (as the reference does), and reloads keep the frozen
  frame path working (verified live: first render then typing updates the
  preview).
- **Preferences & dialogs** (`main.blood`, `shim/griffel_shim.c`):
  Preferences rows now use reference-style title + description rows with
  switches (`GtkSwitch`) instead of full-width toggle buttons; option
  groups are flat checkmark cards updated in place so selecting a scheme
  keeps focus and no longer reverts on Enter; dialogs set a default widget
  (Save for unsaved changes, Close elsewhere) with initial focus on the
  default button and focus return to the editor after closing; recovery rows
  are card-styled with accessible Open/Discard labels; About's
  `transient_for` self-parent bug was fixed (it now parents the About window
  to the main window).
- **Toolbar/table/recents accessibility** (`main.blood`): every formatting
  button and table-size cell carries a tooltip/accessible name; recents
  search/remove controls carry accessible names; the generic toolbar
  collapse/DnD behavior was left to the sibling toolbar pass.

### Verification

- `blood check`: ok.
- `blood test --release`: **89/89 pass** (new assertions cover the tuned
  palette tokens, preview CSS table/footnote/dark-syntax rules, and the
  600 px/full-width defaults).
- `blood build griffel.main --release`: ok (C23 shim builds clean with
  `-Wall -Wextra`).
- Isolated Xvfb (`G_DEBUG=fatal-criticals`, private HOME/XDG, X11 only)
  smoke: tooltip on New ("New Window"), Recovery dialog opens and closes via
  default Return, Preferences opens and closes via default Return, main menu
  renders, search card/search entry focus/Escape works, unsaved-changes
  dialog Escape cancels (app alive), Enter saves and closes (file updated on
  disk), Preferences switch click persists `bigger-text=true`, and selecting
  Dark in Preferences persists `color-scheme=dark` (also after Return/Ctrl+Q
  — regression found and fixed during this pass). Preview first render and
  edit-reload verified live, plus light/sepia/dark captures compared against
  the reference binary.
- Captures and comparison montages: `/tmp/ai-agent/griffel-visual-a11y-parity/`
  (`ba/`, `sm/`, `rl/`, `sc-*`, `cmp_*`). Reference `AdwPreferencesDialog`
  loops an upstream libadwaita critical under the host runtime and could not
  be captured cleanly, so Preferences was compared against `dialogs.rs` and
  the spec; the reference `GRIFFEL_SCHEME` debug hook did not change schemes
  in direct runs, so scheme captures used the `GSETTINGS_BACKEND=keyfile`
  preference instead.

### Remaining gaps (bounded, not claimed)

- Tab bar/tabs from the reference UI (`adw::TabView`) remain absent; Blood
  follows the multi-window model in the spec instead.
- Toolbar collapse/compact layout and rich drag-and-drop remain owned by
  `feat/griffel-toolbar-dnd-parity`; this pass only added tooltips/accessible
  labels to the existing toolbar buttons.
- Statistics button casing follows the spec examples ("Words", "Read Time");
  the reference binary's current `stats.rs` uses lowercase pluralization
  ("words", "reading time") — left consistent with the written spec.
- The About dialog still lacks the reference's diagnostic “problem details”
  expander / release notes; the shortcuts window section list is unchanged.
- Windowed preview layout lives in a separate auxiliary window and still
  needs `windowraise` in no-WM Xvfb; not pixel-verified in this pass.
