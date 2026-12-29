# Blood `0.0.26` Ownership, Reconciler & GTK Traps

## 1. Borrowing, Moving, and Cloning in `draw` and `on`

Blood `0.0.26` rejects moving out of a read-borrowed parameter (`[access] moved_read_param`):

- **Closures receiving `str` or `FileResult`**: parameters are read borrows by default. Clone when moving into a `Msg` variant:
  ```blood
  v.entry_row("name", "Name", s.name, { t => .SetName { text: t.clone() } })
  v.on_file_result("open", { r => .FileDone { res: r.clone() } })
  ```
- **Struct literals inside `draw(s: State, ...)`**: struct literals take ownership of field values. Either `.clone()` a `str` field from `s`, interpolate `"${s.field}"`, or use a borrowing helper like `v.kv_row`:
  ```blood
  v.info_row("file", adw.app.InfoOptions { title: "File", value: s.last_file.clone() })
  // or zero-clone sugar:
  v.kv_row("File", "", s.last_file)
  ```
- **Non-`Copy` `Msg` enums**: derive `@derive(Eq, Show)` (omit `Copy`) and pattern-match with `match move msg`:
  ```blood
  pub fn on(mut s: State, move msg: Msg, mut cmds: adw.app.Cmds<Msg>) {
      match move msg {
          .SetName { text } => s.name = move text
          .Clear => s.name = ""
      }
  }
  ```

## 2. Services and `provide`

- `adw.app.launch` / `adw.app.launch_with` wire `LiveBackend` internally — only provide `{ gobject.Sys, gtk.Sys, adw.Sys }`.
- `adw.app.run` expects `Backend` in scope — provide `{ gobject.Sys, gtk.Sys, adw.Sys, adw.app.LiveBackend }` (for live runs) or `{ adw.app.TestBackend }` (for headless tests).
- Never depend on `adw` or `adw.app` in a plain GTK4 app; depend only on `gobject` and `gtk`, and provide `{ gobject.Sys, gtk.Sys }`.

## 3. Controlled Inputs & Event Probing

- All interactive widgets (`Switch`, `CheckButton`, `Entry`, `EntryRow`, `Scale`, `SpinRow`, `ComboRow`, `ListBox`, `ExpanderRow`, `BottomSheet`, `ViewStack`) are **controlled**: if `on` rejects, clamps, or normalizes a user edit, `adw.app` records the native value before dispatch and writes Blood's authoritative state back on the next render.
- **Keep `draw` pure and lightweight**: payload events (`EV_TOGGLED`, `EV_TEXT_CHANGED`, `EV_VALUE_CHANGED`, `EV_SELECTED`, `EV_FILE_CHOSEN`, `EV_MENU_ACTION`, `EV_WAKE`, `EV_TICK`) re-enter `draw` in probe mode to invoke the matching inline callback without storing heap closures. Do filtering, sorting, and formatting in `on` (cached on `State`), not inside `draw`.

## 4. Keys and `v.memo`

- **Dynamic lists:** always use explicit keyed methods with stable entity IDs (`"item_${item.id}"`), never loop indices and never unkeyed sugar inside conditional/dynamic blocks.
- **Duplicate keys:** check `stats.duplicate_keys == 0u64` in headless tests. Two siblings with the same key under one container alias in the reconciler and increment `stats.duplicate_keys`.
- **`v.memo(key, rev)`:** increment `rev` whenever *any* state read inside the memo body changes — including text, flags, or values captured by click messages inside the memo. `on_tick` inside `v.memo` stays armed across cache hits and updates whenever `rev` changes.

## 5. Direct GTK4 / GIR & Linear `Owned<T>` Ownership

When using `pkg/gobject`, `pkg/gtk`, or `pkg/adw` directly (without `adw.app`):

- `gobject.Owned<T>` is a `linear struct` — the compiler rejects code that forgets to consume it. Release every owned widget/object with `defer gobject.unref(move obj)`, or replace stored `Option<Owned<T>>` fields in one line via `gobject.replace_owned(move old, move next)`.
- For direct-mode event routing (without `adw.app`), use `gobject.SlotTable<Action>` + `gobject.SlotScope` instead of manual `u32` slot offset arithmetic: generational `u32` tokens reject stale queued events after `free`/`release_all` and prevent slot leaks when rebuilding dynamic shelves or pages.
- Extract a borrowed handle without consuming ownership via `gobject.as_handle(obj)`. Never store a borrowed `Handle` past the owner's lifetime.
- Generated GIR methods live on `gtk.<ClassName>` and `adw.<ClassName>` (`gtk.Calendar.new()`, `adw.Carousel.append(...)`) and require `gtk.GirSys` / `adw.GirSys` in `provide { ... }`.
- Media, navigation, dialog, GPU scene, virtual grid/list, reorder, and event primitives are built directly into `pkg/gtk` and `pkg/adw` (zero app-side C shims needed):
  - `pkg/gtk` media/widgets/controllers: `gtk.texture_from_pixels` / `texture_from_encoded` / `texture_download_bgra`, `gtk.picture_new` / `picture_set_texture`, `gtk.overlay_new`, `gtk.popover_new`, `gtk.dropdown_new`, `gtk.spin_button_new`, `gtk.spinner_new`, `gtk.css_provider_new` / `css_provider_load` / `css_provider_remove`, `gtk.widget_color`, `gtk.widget_set_cursor`, `gtk.widget_connect_click(w, slot, button, phase)` (`PropagationPhase.Capture` for composite widgets like `AdwViewSwitcher`, `EV_PRESS`), `gtk.widget_connect_state_flags` (`EV_STATE_FLAGS`, `is_hovered`), `gtk.widget_add_drag_source` / `widget_add_drop_target(w, tag, slot, actions, motion_slot)` (`EV_DROP` + `EV_DROP_MOTION` + `EV_DROP_LEAVE` decoded via `drop_x`/`drop_y`/`drop_is_top_half`), `gtk.box_reorder_after`, `gtk.listbox_move_row`, idempotent `gtk.widget_set_css_class` / `widget_set_visible_if_changed` / `label_set_text_if_changed`, `str`-taking setters (`button_set_label`, `button_set_icon`, `widget_set_tooltip`, `entry_set_placeholder`, `stack_set_visible`, etc.), `gtk.editable_text`, `gtk.Sys.scrolled_connect_scroll` (`EV_SCROLL_CHANGED` decoded via `gtk.scroll_value` / `gtk.scroll_max`), `gtk.CONN_ENTRY_ACTIVATE` (`EV_ACTIVATED`), `gtk.Sys.widget_connect_first_frame`, `gtk.CONN_APP_ACTIVATE` (`EV_APP_ACTIVATE`).
  - `pkg/gtk` GPU GSK scenes (`gtk.Scene`): `gtk.scene_new(resize_slot)` + `gtk.scene_picture_new` + `gtk.SceneDraw` (`fill_rect`, `draw_texture`, `draw_paintable`, `linear_gradient`, `radial_gradient`, `border`, `push_clip`, `push_rounded_clip`, `push_opacity`, `push_blur`, `pop`, `save`, `restore`, `translate`, `scale`) + `gtk.scene_submit` — renders inside GTK4's GPU `GtkSnapshot` pipeline with automatic `EV_RESIZE` and zero C.
  - `pkg/gtk` virtualized grids/lists (`gtk.VirtualView`): `gtk.virtual_grid_new(ui_xml, root_id, options)` / `gtk.virtual_list_new` + `vview_bind_{text,tooltip,texture,icon,fraction,visible,css_class,click_action,hover_class}` + `vview_{begin_batch,end_batch,set_len,set_text,set_texture,set_float,set_flags,set_flag_bit}` — zero-flicker recycled multi-widget cells with `EV_ITEM_BIND`/`EV_ITEM_UNBIND`/`EV_ITEM_ACTION` (`gtk.item_index`, `gtk.item_action`) and O(1) live updates.
  - `pkg/adw`: `adw.nav_view_new(pop_slot)` (`EV_NAV_POPPED`) + `adw.nav_page_new` / `nav_page_title` / `nav_page_tag` / `nav_view_pop_to_tag`, `adw.dialog_new(title, close_slot)` + `adw.prefs_dialog_new(close_slot)` (`EV_DIALOG_CLOSED`) + `adw.prefs_page_new`, `adw.view_switcher_bar_new`, `adw.view_stack_reorder_pages` (in-place batch-suppressed page reorder preserving widgets & active tab), `adw.CONN_VIEW_SWITCHER_POLICY` (`EV_POLICY_CHANGED`), `adw.breakpoint_bin_new` + `adw.Sys.breakpoint_bin_add_max_width` (`EV_BREAKPOINT_CHANGED`), `adw.password_entry_row_new`, `adw.wrap_box_new`, `adw.avatar_new`, `str`-taking setters (`view_stack_set_visible`, `nav_page_set_title`, `prefs_group_set_title`, `action_row_set_title`/`subtitle`, `banner_set_title`, `dialog_set_title`), `adw.CONN_ACTION_ROW_ACTIVATED` / `adw.CONN_ENTRY_ROW_ACTIVATED` (`EV_ACTIVATED`).
- `.ui` files with `<signal .../>` tags are stripped automatically by `gtk.Template.from_xml` so `GtkBuilder` loads cleanly; connect signals via the generated typed `connect_*` methods or `gobject.Sys.connect_void`.
- `gtk.Template.get_checked<T>(id, "GtkButton")` verifies the runtime GType via `g_type_check_instance_is_a` and fails with `gobject.GError.InvalidArgument` on mismatch.
