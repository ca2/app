# `innate_ui` Strategy for Linux & POSIX Windowing Systems

## Overview

`::innate_ui` provides lightweight dialog and control primitives (`dialog`, `window`, `still`, `button`, `icon`, `menu`) used by system-level UI such as `show_about_box()`, `show_lines_box()`, and operating system information dialogs.

The base interfaces live in **`acme/innate_ui`** (`CLASS_DECL_ACME`) so that `innate_ui` is usable from `acme`-only UI applications all the way up through `apex`, `aura`, `axis`, `berg`, and `core`.

## Why Linux & POSIX Standardize on `innate_ui_berg` + `innate_ui_micro`

On single-toolkit OSes (Windows -> `innate_ui_win32`, macOS -> `innate_ui_appkit`), a single native toolkit plugin is stable and straightforward.

On Linux and POSIX systems (FreeBSD, OpenBSD, NetBSD, Solaris/illumos, etc.), users run many different desktop environments and window managers (GNOME/GTK4, KDE Plasma/Qt6, Xfce/GTK3, LXQt2/Qt6, Sway, Hyprland, i3, Openbox, etc.) on X11 and Wayland. Maintaining, building, and dynamically loading separate per-DE native plugins (`innate_ui_gtk4`, `innate_ui_gtk3`, `innate_ui_kde6`, `innate_ui_lxq2`, `innate_ui_motif`) introduces:

- **Event-loop & runtime conflicts** when mixing GTK/Qt/Xt main loops with `acme_windowing_x11` or `acme_windowing_wayland`.
- **Distro ABI fragility** across `glibc`, `libstdc++`, GTK3/GTK4, and Qt5/Qt6 versions.
- **Disproportionate maintenance** for simple dialogs.

Following the industry consensus on Linux (CLion/JetBrains, Chromium, VS Code, Firefox, Blender):
1. **Application dialogs** (About box, OS info, alerts) are rendered uniformly by ca2's own UI stack via **`innate_ui_berg`** and **`innate_ui_micro`**.
2. **Desktop-native touchpoints** (file open/save pickers, dark-mode/accent-color settings, notifications, URI launching) are delegated to **XDG Desktop Portal (D-Bus)** where available, so GNOME/KDE/Xfce/LXQt show native file pickers with zero GTK/Qt linking.

## Two-Tier Architecture

| Module | Location | Baseline Dependency | Purpose |
| :--- | :--- | :--- | :--- |
| **`innate_ui_berg`** | `source/app/innate_ui_berg` | `berg` (+ `aura`, `apex`, `acme`) | Primary backend when `berg` UI is available. Renders `::innate_ui` dialogs using ca2's `berg`/`aura` UI (`::user::interaction`, `::user::button`, `::user::still`) with full ca2 theming, HiDPI scaling, and typography. Loaded dynamically via factory so `acme`/`apex` never depend on `berg`. |
| **`innate_ui_micro`** | `source/app/innate_ui_micro` | **`acme` only** | Baseline backend for `acme`-only UI applications, `apex`/`aura` apps below `berg`, early startup, and fallback when `innate_ui_berg` is not loaded or unavailable. Built on `acme/user/micro` (`::micro::dialog`, `::micro::button`, `::micro::still`) and `acme_windowing` / `nano::graphics`. |

## Runtime Selection & Fallback Chain (`defer_innate_ui`)

1. If a platform `node` registers an explicit native backend (e.g. `innate_ui_win32` on Windows or `innate_ui_appkit` on macOS), that backend is used.
2. Otherwise, `system::defer_innate_ui()` checks `get_innate_ui_toolkit_id()`:
   - At `berg` level on Linux/POSIX, `berg::system::get_innate_ui_toolkit_id()` returns `"berg"` and loads `factory("innate_ui", "berg")`.
   - Below `berg` level (or if loading `innate_ui_berg` fails), it automatically falls back to `factory("innate_ui", "micro")`.
3. `apex/innate_ui/*.h` remains as thin compatibility forwarding headers pointing to `acme/innate_ui/*.h`.
