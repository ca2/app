# ca2 C++ Conventions & Idioms

Reference for writing idiomatic C++ code in the ca2 framework.

## Module File Layout

A standard ca2 library or application directory contains:

| File | Role |
| :--- | :--- |
| `platform.h` / `platform.cpp` | Precompiled header (must be the first `#include "platform.h"` in every `.cpp` file). |
| `_.h` / `_.cpp` | Module entry header (declares `CLASS_DECL_<MODULE>`, forward declarations, and core includes). |
| `_library.h` | Internal library header (when present). |
| `_factory.cpp` | Factory registration entry point for plugin/library modules. |
| `application.h` / `application.cpp` | Application class inheriting from `::acme::application`, `::apex::application`, `::aura::application`, `::berg::application`, `::bred::application`, or `::core::application`. |
| `document.h/.cpp`, `main_frame.h/.cpp`, `impact.h/.cpp` | Document / Frame / Impact (View) classes for `berg`/`core` GUI apps. |
| `CMakeLists.txt`, `*.vcxproj`, `*.def` | Build definitions and Windows symbol export definitions. |
| `application.txt` / `library.txt`, `_dependencies.txt`, `_references.txt` | Metadata consumed by `application_build_helper`. |

## Naming Conventions

- **Namespaces**: Match the module directory/project name (e.g., `namespace app_simple_application`, `namespace platform`, `namespace user`, `namespace file`).
- **Member variables**: Prefixed with `m_` plus type hint:
  - `m_p*` — raw or smart pointer (e.g., `m_ppaneimpact`, `m_pdocMenu`, `m_pfilesystemoptions`)
  - `m_b*` — boolean (e.g., `m_bImaging`, `m_bNetworking`, `m_bLicense`)
  - `m_str*` — string (e.g., `m_strAppId`, `m_strAppName`)
  - `m_path*` — `::file::path` (e.g., `m_pathApplicationText`)
  - `m_e*` — enum/flags (e.g., `m_egraphicsoutputpurpose`)
- **Parameters**: Prefixed by type hint (`prequest` for `::request *`, `pfactory` for `::factory::factory *`).
- **Virtual inheritance**: Application and framework classes commonly use `virtual public` inheritance (e.g., `class CLASS_DECL_APP_SIMPLE_APPLICATION application : virtual public ::berg::application`).
- **Unicode identifiers**: ca2 uses UTF-8 symbols in helper APIs (e.g., `øconstruct`, `ødefer_construct`, `λ.h`). Save all source files as UTF-8.

## Ownership, Factories & Application Macros

- **Smart pointers**: Use `::pointer<T>` for reference-counted ca2 objects (built on `::subparticle` / `::particle` / `::matter` / `::object`).
- **Construction**: Use `øconstruct(...)`, `ødefer_construct(...)`, or `__initialize_new ...` rather than raw unmanaged `new`.
- **Factory registration** (typically in `init_instance()` or `_factory.cpp`):
  ```cpp
  factory()->add_factory_item<::my_app::document>();
  factory()->add_factory_item<::my_app::main_frame>();
  factory()->add_factory_item<::my_app::impact>();
  ```
- **Application boilerplate**:
  - In `application.h`:
    ```cpp
    __DECLARE_APPLICATION_RELEASE_TIME();
    ```
  - In `application.cpp`:
    ```cpp
    __IMPLEMENT_APPLICATION_RELEASE_TIME(my_app);
    IMPLEMENT_APPLICATION_FACTORY(my_app);
    ```
- **Logging**: Stream-style helpers on particles/objects, e.g.:
  ```cpp
  information() << "Message text";
  ```
- **Static vs. Shared Builds**:
  - Shared builds export symbols via `CLASS_DECL_<MODULE>` (defined in `_.h`).
  - Static builds define `CUBE` so factory and symbol macros link statically without DLL import/export mismatches.
- **Debugging**: `source/app/acme/_.natvis` provides Visual Studio Natvis visualizers for `acme` strings and core types.
