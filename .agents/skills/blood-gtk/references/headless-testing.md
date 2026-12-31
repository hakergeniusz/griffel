# Headless Testing with `TestBackend` and `TestControl`

`adw.app` apps test deterministically with zero X11/Wayland display server inside normal `blood test --release`.

## Minimal Pattern

```blood
test "my_app_flow" {
    provide { adw.app.TestBackend } {
        let runner = adw.app.TestRunner.open<State, Msg>(
            adw.app.RunConfig { title: "My App" },
            State {},
        )?
        defer runner.close()

        let s0 = runner.render(draw)?
        assert s0.duplicate_keys == 0u64

        // Inject synthetic user events by widget key
        assert adw.app.TestControl.push_click("save_btn")
        assert adw.app.TestControl.push_text("name_entry", "Ada")
        assert adw.app.TestControl.push_toggle("dark_sw", true)
        assert runner.pump(draw, on)? == 3u64

        // Assert both application state and committed widget properties
        assert runner.state.name == "Ada"
        let w = adw.app.TestControl.find_key("greeting_lbl")
        assert w is .Some(lbl) && lbl.text == "Hello, Ada"

        // Assert zero widget leaks on close
        runner.close()
        assert adw.app.TestControl.counters().live_widgets == 0u64
    }
}
```

## Discovering Auto-Keys for Sugar Widgets

Unkeyed sugar methods assign deterministic per-container keys:

- `v.title1` → `t1#0`, `v.title2` → `t2#N`, `v.heading` → `hd#N`, `v.caption` → `cap#N`, `v.text` → `lbl#N`
- `v.btn` / `v.pill` / `v.primary_pill` / `v.danger_pill` → `btn#N`, `v.icon_btn` → `ibtn#N`
- `v.toggle_row` → `sw#N`, `v.text_row` → `en#N`, `v.action` → `act#N`, `v.kv_row` → `kv#N`, `v.combo` → `cmb#N`, `v.spin` → `spn#N`, `v.slider` → `sld#N`

For widgets you assert heavily in tests, explicit keyed methods (`v.button("save", ...)`) keep tests resilient when sibling widgets move.

## `TestControl` Inspection & Event Injection Cheat Sheet

**Inspect:**
- `TestControl.find_key(key) -> Option<TestWidget>` (`.text`, `.title`, `.subtitle`, `.active`, `.value`, `.selected_idx`, `.selected_u32`, `.css_classes`, `.sensitive`, `.visible`, `.show_content`, `.page_titles`, `.children`, `.slot`, `.handle`)
- `TestControl.counters() -> TestCounters` (`.widgets_created`, `.widgets_destroyed`, `.live_widgets`, `.prop_mutations`, `.vlist_uploads`, `.canvas_uploads`)
- `TestControl.toasts()`, `TestControl.alerts()`, `TestControl.file_dialogs()`, `TestControl.shortcuts()`, `TestControl.timers()`, `TestControl.breakpoints()`, `TestControl.color_scheme()`, `TestControl.window_closed()`, `TestControl.tick_active()`

**Inject:**
- `push_click(key)` — `Button`, `IconButton`, `ActionRow`, `Banner`
- `push_toggle(key, active)` — `Switch`, `SwitchRow`, `CheckButton`, `ToggleButton`, `ExpanderRow`, `BottomSheet`
- `push_text(key, text)` — `Entry`, `SearchEntry`, `EntryRow`
- `push_value(key, val)` — `Scale`, `SpinRow`
- `push_select(key, idx)` — `ListBox`, `ComboRow`
- `push_vlist_activate(key, row_idx)` — `VList` / `vlist_slot`
- `push_view_changed(key, page_name)` — `ViewStack`
- `push_menu_action(action)` — `MenuButton` item or `v.shortcut`
- `push_alert_response("confirm" | "cancel")` — latest `Cmds.alert`
- `push_file_chosen(tag, .Some(path) | .None)` and `push_file_failed(tag, message)` — `Cmds.open_file` / `save_file` / `select_folder`
- `push_wake(tag, payload)` — `v.on_wake`
- `push_all_timeouts()` / `push_timeout(id)` — `Cmds.after`
- `push_tick(frame_time_us)` — `v.on_tick`
- `push_close()` — window close request

## Testing Controlled-Input Rejection

`TestBackend` mutates the simulated widget immediately when `push_toggle`/`push_text`/`push_value` runs — matching real GTK4. After `runner.pump(draw, on)?`, assert `TestControl.find_key(key)` was reconciled back to the authoritative `runner.state` value.
