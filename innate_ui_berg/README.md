# `innate_ui_berg`

`::innate_ui` implementation backed by ca2's `berg`/`aura` UI (`::simple_frame_window`, `::user::still`, `::user::button`).

## Role

- Exceptionally depends on `berg` (loaded dynamically via `factory("innate_ui", "berg")`, so `acme` and `apex` never have a compile-time dependency on `berg`).
- Used as the primary `::innate_ui` backend on Linux and POSIX windowing systems when running at `berg` level or above, providing full ca2 theming, dark mode, HiDPI scaling, and typography across GNOME, KDE, Xfce, LXQt, and standalone X11/Wayland window managers.
- Below `berg` level (or if unavailable), `defer_innate_ui()` automatically falls back to `innate_ui_micro`.

See [acme/innate_ui/README.md](../acme/innate_ui/README.md) for the full strategy.
