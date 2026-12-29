---
name: blood-gtk
description: Build, modify, or test GTK4 and Libadwaita desktop applications in Blood (`0.0.26`) using `blood-gtk` (`adw.app` Elm/TEA UI, headless `TestRunner`/`TestBackend` tests, plain GTK4 without Libadwaita, GIR bindings, or `.ui` templates).
---

Target toolchain: **Blood `0.0.26`**, Clang 18+ (`-std=c23`).

## 1. Choose the layer first

| Goal | Packages to depend on | Entry pattern |
| --- | --- | --- |
| Standard GNOME / Libadwaita desktop app (default) | `gobject`, `gtk`, `adw`, `adw.app` | `adw.app.launch` / `adw.app.launch_with` + `TestRunner` |
| Plain GTK4 app (no `libadwaita-1` linkage) | `gobject`, `gtk` | `gtk.app_new` + `gobject.Owned<T>` + `defer gobject.unref` |
| GPU/media/virtual-grid imperative app (zero C) | `gobject`, `gtk`, (`adw`) | `gtk.Scene` (GSK paintable) + `gtk.VirtualView` (`GridView`/`ListView`) + `GdkTexture` + pull-mode events |
| Custom GTK4/Adwaita widget not wrapped by `adw.app` | `gobject`, `gtk`, (`adw`) | Generated `gtk.<Class>.<method>` / `adw.<Class>.<method>` + `gtk.Template` |

Every `blood-gtk` dependency entry in `package.blood` requires `allow_ffi: true`. Run `blood pkg lock` once after adding or updating git dependencies.

## 2. Write / Not (first-attempt rules)

| Write | Not |
| --- | --- |
| `pub enum Msg`, `pub struct State`, `pub fn main() -> u8` | Bare non-`pub` exported types or `main` |
| Leading-dot enum variants: `.Inc`, `.Both`, `.Destructive` | Qualified `Msg.Inc` or `Expand.Both` where type is known |
| `t.clone()` inside `str -> Msg` closures and struct literals reading borrowed `s` | Moving a borrowed parameter `t` or `s.field` directly into a struct/variant |
| `cmds.alert(AlertOptions { heading: "...", ... }, .Confirm)` | Positional 4-string `cmds.alert(...)` |
| `v.info_row(k, InfoOptions { title: "...", value: "..." })` or unkeyed `v.kv_row(title, sub, val)` | 4-string `v.info_row(k, t, s, v)` |
| `v.status_page(k, StatusOptions { icon: "...", title: "...", description: "..." })` | 4-string `v.status_page(k, i, t, d)` |
| `v.scale(k, val, Range { min: 0.0, max: 100.0, step: 1.0 }, cb)` and `v.spin_row(..., val, Range { ... }, cb)` | Positional `(min, max, step, val)` floats |
| `v.combo_row(k, title, sub, items[..], sel, cb)` | Newline-delimited `"A\nB\nC"` strings |
| `v.expand(.Both)` / `v.expand(.Horizontal)` / `v.hexpand(true)` | `v.expand(true, false)` |
| `v.on_file_result("tag", { r => .Done { res: r.clone() } })` when errors matter | Assuming `v.on_file`'s `.None` means user cancel only |
| Explicit stable entity keys (`"row_${item.id}"`) for dynamic/filtered/reordered lists | Loop indices (`"row_${i}"`) or unkeyed sugar inside conditional/dynamic lists |
| Keep `draw` pure and cheap (no sorting/parsing/I/O inside `draw`) | Heavy work inside `draw` (payload events re-enter `draw` to probe handlers) |
| `provide { gobject.Sys, gtk.Sys, adw.Sys }` around `adw.app.launch` | Adding `adw.app.LiveBackend` manually when using `adw.app.launch` (`launch` provides it) |
| `v.show_content(true)` on `split_view` after sidebar selection | Leaving collapsed mobile navigation stuck on the sidebar |
| `defer gobject.unref(move obj)` for every `gobject.Owned<T>` | Dropping a `linear struct Owned<T>` (compile error) |

## 3. Inner loop (every app or change)

1. **Inspect exact signatures from the repo** — never guess parameter order or names:
   ```sh
   blood map --sig pkg/adw.app/view.blood
   blood map --sig pkg/adw.app/sugar.blood
   blood map --sig pkg/adw.app/cmds.blood
   ```
2. **Write headless tests alongside the app** using `provide { adw.app.TestBackend }` + `adw.app.TestRunner.open` + `adw.app.TestControl`. Assert state transitions, widget properties, `stats.duplicate_keys == 0u64`, and `TestControl.counters().live_widgets == 0u64` after `close()`.
3. **Compile, lint, and test headlessly** (zero display server needed):
   ```sh
   blood check
   blood lint
   blood test --release
   ```
4. **Verify live GTK4 with fatal warnings** before finishing (use `xvfb-run -a` if headless):
   ```sh
   blood build my_app.main --release -o target/my_app
   G_DEBUG=fatal-criticals,fatal-warnings GSK_RENDERER=cairo ./target/my_app --screenshot /tmp/out.png
   ```

Done means: `blood check` passes, `blood lint` reports zero advices in app code, headless `blood test --release` passes with zero leaked widgets, and the live GTK4 render exits 0 under `G_DEBUG=fatal-criticals,fatal-warnings`.

## 4. Detailed references (load on demand)

- **Widget catalog, sugar helpers, options structs, `Cmds`, and modifiers:** read [`references/widgets.md`](references/widgets.md).
- **Blood `0.0.26` ownership, `linear Owned<T>`, controlled inputs, `v.memo`, and plain GTK4/GIR rules:** read [`references/ownership-and-traps.md`](references/ownership-and-traps.md).
- **Headless `TestRunner` & `TestControl` testing recipes:** read [`references/headless-testing.md`](references/headless-testing.md).
- **CI-compiled starter recipes:** see [`examples/`](examples/) (`counter`, `form_validation`, `list_detail`, `non_copy_msg`, `plain_gtk`).
