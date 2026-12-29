# `adw.app` Widget, Modifier & Command Reference

Always verify exact signatures directly with `blood map --sig pkg/adw.app/` when in doubt.

## Config & Option Types (`adw.app`)

```blood
RunConfig {
    app_id: str = "org.bloodlang.App", title: str = "Blood App",
    width: i32 = 800i32, height: i32 = 600i32, resizable: bool = true,
    color_scheme: adw.ColorScheme = .Default, css: str = "",
    screenshot_path: Option<str> = .None,
}
AlertOptions  { heading: str, body: str = "", cancel_label: str = "Cancel", confirm_label: str = "Confirm", appearance: adw.ResponseAppearance = .Default }
InfoOptions   { title: str, subtitle: str = "", value: str = "" }
StatusOptions { icon: str = "", title: str, description: str = "" }
Range         { min: f64 = 0.0, max: f64 = 100.0, step: f64 = 1.0 }
MenuItem      { label: str, action: str, accel: str = "" }
Expand        // .None | .Horizontal | .Vertical | .Both
FileResult    // .Chosen { path: str } | .Cancelled | .Failed { message: str }
```

## Containers (Keyed vs Auto-Keyed Sugar)

Use auto-keyed sugar for static layouts; use explicit keyed methods with stable entity IDs inside loops or dynamic branches.

| Keyed (`view.blood`) | Auto-keyed sugar (`sugar.blood`) | Notes |
| --- | --- | --- |
| `v.toolbar_view(k, title, sub) { mut v => ... }` | `v.page(title, sub) { mut v => ... }` / `v.page_with(t, s, max_w) { ... }` | Inside `toolbar_view`, use `v.header_start`, `v.header_end`, `v.header_button_start`, `v.header_button_end` |
| `v.vbox(k, spacing) { mut v => ... }` | `v.col(spacing) { mut v => ... }` | Vertical `GtkBox` |
| `v.hbox(k, spacing) { mut v => ... }` | `v.row(spacing) { mut v => ... }` / `v.center_row(spacing) { ... }` | Horizontal `GtkBox` |
| `v.clamp(k, max_px) { mut v => ... }` | *(built into `v.page`)* | `AdwClamp` |
| `v.scroll(k) { mut v => ... }` | `v.scrollable { mut v => ... }` | `GtkScrolledWindow` |
| `v.prefs_page(k) { mut v => ... }` | `v.prefs { mut v => ... }` | `AdwPreferencesPage` |
| `v.prefs_group(k, title, desc) { mut v => ... }` | `v.section(title, desc) { mut v => ... }` | `AdwPreferencesGroup` |
| `v.listbox(k, mode, sel_idx, on_sel) { ... }` | — | Interactive `GtkListBox` (`sel_idx = -1i32` clears selection) |
| `v.listbox_static(k, mode) { ... }` | `v.card { mut v => ... }` | Non-interactive `GtkListBox` (`card` adds `.css("boxed-list")`) |
| `v.split_view(k, sb_title, ct_title, bp_sp) { ... }` | — | Use `v.sidebar { ... }` + `v.content { ... }`; follow with `v.show_content(bool)` for narrow screens |
| `v.bottom_sheet(k, open, on_toggle) { ... }` | — | Use `v.content { ... }` + `v.sheet { ... }` |
| `v.expander_row(k, title, sub, expanded, on_toggle) { ... }` | `v.expander(title, sub, expanded, on_toggle) { ... }` | Collapsible `AdwExpanderRow` |
| `v.view_stack(k, visible, with_switcher, on_change) { ... }` | — | Hosts `v.view_page(name, title, icon) { ... }` |
| `v.memo(k, rev) { mut v => ... }` | — | O(1) subtree skip when `rev` is unchanged |

## Leaf Widgets

| Keyed (`view.blood`) | Auto-keyed sugar (`sugar.blood`) | Event signature |
| --- | --- | --- |
| `v.label(k, text)` | `v.text(s)`, `v.title1(s)`, `v.title2(s)`, `v.heading(s)`, `v.caption(s)` | none |
| `v.button(k, label, msg)` | `v.btn`, `v.pill`, `v.primary_pill`, `v.danger_pill` | `move msg: Msg` |
| `v.icon_button(k, icon, tip, msg)` | `v.icon_btn(icon, tip, msg)` | `move msg: Msg` |
| `v.menu_button(k, icon, tip, items, on_action)` | — | `str -> Msg` (`items: [MenuItem]`) |
| `v.check_button(k, label, active, on_toggle)` | `v.check(label, active, on_toggle)` | `bool -> Msg` |
| `v.toggle_button(k, label, active, on_toggle)` | `v.toggle(label, active, on_toggle)` | `bool -> Msg` |
| `v.switch(k, active, on_toggle)` | `v.switch_btn(active, on_toggle)` | `bool -> Msg` |
| `v.entry(k, placeholder, value, on_change)` | `v.entry_box(value, placeholder, on_change)` | `str -> Msg` *(note arg order!)* |
| `v.search_entry(k, placeholder, value, on_change)` | `v.search(value, placeholder, on_change)` | `str -> Msg` *(note arg order!)* |
| `v.scale(k, value, range, on_change)` | `v.slider(value, range, on_change)` | `f64 -> Msg` |
| `v.progress_bar(k, fraction, text)` | `v.progress(fraction, text)` | none |
| `v.image(k, icon, px)` | `v.icon(icon, px)` | none |
| `v.separator(k, orient)` | `v.divider()` | none |
| `v.action_row(k, title, sub, msg)` | `v.action(title, sub, msg)` | `move msg: Msg` |
| `v.info_row(k, InfoOptions { ... })` | `v.info(InfoOptions { ... })`, `v.kv_row(title, sub, val)` | none |
| `v.switch_row(k, title, sub, active, on_toggle)` | `v.toggle_row(title, sub, active, on_toggle)` | `bool -> Msg` |
| `v.entry_row(k, title, value, on_change)` | `v.text_row(title, value, on_change)` | `str -> Msg` |
| `v.combo_row(k, title, sub, items, sel, on_select)` | `v.combo(title, sub, items, sel, on_select)` | `u32 -> Msg` (`items: [str]`) |
| `v.spin_row(k, title, sub, value, range, on_change)` | `v.spin(title, sub, value, range, on_change)` | `f64 -> Msg` |
| `v.status_page(k, StatusOptions { ... })` | `v.status(StatusOptions { ... })` | none |
| `v.banner(k, title, btn, revealed, msg)` | `v.banner_bar(title, btn, revealed, msg)` | `move msg: Msg` |
| `v.vlist(k, rows_tsv, rev, on_activate)` | — | `u32 -> Msg` (`"BADGE\tTITLE\tSUB\n"`) |
| `v.vlist_slot(k, on_activate)` | — | `u32 -> Msg` (populated via `cmds.set_vlist_rows`) |
| `v.canvas(k, w, h, cmds_slice, rev)` | — | none (`gtk.CanvasDraw`) |
| `v.scene(k, w, h, draw, rev)` / `v.scene_resized(k, w, h, draw, rev, on_resize)` | — | `(i32, i32) -> Msg` (`gtk.SceneDraw` GPU paintable) |
| `v.virtual_grid(k, ui_xml, root_id, opts, on_ev)` / `v.virtual_list(...)` | — | `VirtualEvent -> Msg` (mutated via `cmds.vview`) |

## Subscriptions & Shortcuts (Declared inside `draw`)

- `v.shortcut(action, accel, move msg)` — e.g. `v.shortcut("save", "<Control>s", .Save)`
- `v.on_file_result(tag, { r => .FileDone { res: r.clone() } })` — distinguishes `FileResult.Chosen`, `.Cancelled`, `.Failed`
- `v.on_file(tag, { opt => .FilePicked { path: opt.clone() } })` — simplified `Option<str>` (`Chosen` vs cancelled/failed)
- `v.on_wake(tag_u32, { payload => .Wake { payload } })` — receives cross-thread `adw.app.wake(tag, payload)`
- `v.on_tick(active_bool, { frame_us => .Tick { frame_us } })` — vsync `GdkFrameClock` tick (auto-disarms when `false`)

## Post-Node Modifiers (Apply to the Last Declared or Closed Node)

- `v.css("suggested-action")`, `v.css_all(["pill", "suggested-action"])`
- `v.margins(top, bottom, start, end)`, `v.margin_all(px)`, `v.pad(px)`
- `v.expand(.Both | .Horizontal | .Vertical | .None)`, `v.hexpand(bool)`, `v.vexpand(bool)`
- `v.align(halign, valign)` (`gtk.Align`: `.Fill`, `.Start`, `.End`, `.Center`, `.BaselineFill`)
- `v.sensitive(bool)`, `v.visible(bool)`, `v.tooltip(str)`, `v.size_request(w, h)`
- `v.xalign(f32)`, `v.wrap(bool)`, `v.selectable(bool)` (`Label` only)
- `v.show_content(bool)` (`SplitView` only)

## Commands (`mut cmds: adw.app.Cmds<Msg>` in `on`)

- `cmds.send(move msg)` — immediate follow-up message before render
- `cmds.after(delay_ms, move msg)` — one-shot GLib timer
- `cmds.toast(title, timeout_sec)` — `AdwToast`
- `cmds.alert(AlertOptions { heading: "...", body: "...", confirm_label: "Delete", appearance: .Destructive }, .ConfirmDelete)`
- `cmds.set_color_scheme(adw.ColorScheme)` — `.Default`, `.ForceLight`, `.PreferLight`, `.PreferDark`, `.ForceDark`
- `cmds.open_file(tag, title)`, `cmds.save_file(tag, title, initial_name)`, `cmds.select_folder(tag, title)`
- `cmds.set_vlist_rows(key, move rows_tsv)` — zero-retention upload to `v.vlist_slot(key, ...)`
- `cmds.vview(key, VirtualOp)` — configure bindings (`BindText`, `BindTexture`, `BindClickAction`, ...) and mutate items (`SetLen`, `SetText`, `SetTexture`, `SetFlags`, `SetColumns`) on `v.virtual_grid` / `v.virtual_list`
- `cmds.quit()` — closes window cleanly
