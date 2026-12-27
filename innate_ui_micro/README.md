# `innate_ui_micro`

`acme`-only `::innate_ui` implementation built on `acme/user/micro` (`::micro::dialog`, `::micro::still`, `::micro::button`) and `acme_windowing` / `nano::graphics`.

## Role

- Serves as the baseline `::innate_ui` backend for **`acme`-only UI applications** and any layer below `berg` (`acme`, `apex`, `aqua`, `aura`, `axis`).
- Serves as the universal fallback on Linux and POSIX windowing systems when `innate_ui_berg` is unavailable.
- Zero external toolkit dependencies (no GTK, Qt, or Motif).

See [acme/innate_ui/README.md](../acme/innate_ui/README.md) for the full strategy.
