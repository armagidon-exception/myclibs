# myclibs

A small collection of C utilities, each with its own header and source pair.

## Requirements

- C23 with GNU extensions (`-std=gnu23`).
- GCC 14 or newer, or Clang 16 or newer.
- A POSIX-compliant system. The arena allocator uses `mmap`/`munmap`, so
  Windows is not supported.

## Contents

| Header | Source | Provides |
| --- | --- | --- |
| `<myclibs/arena.h>` | `src/arena.c` | Arena allocator |
| `<myclibs/mempool.h>` | `src/mempool.c` | Fixed-size block pool |
| `<myclibs/slice.h>` | `src/slice.c` | Non-owning byte slices |
| `<myclibs/dynarr.h>` | `src/dynarr.c` | Growable arrays |
| `<myclibs/safety.h>` | | `myclibs_check()` assertion macro |

## Building

With CMake:

```text
cmake -S . -B build
cmake --build build
```

As a subdirectory or FetchContent dependency:

```cmake
add_subdirectory(path/to/myclibs myclibs)
target_link_libraries(app PRIVATE myclibs::myclibs)
```

Or compile the sources directly:

```text
cc -std=gnu23 -Iinclude app.c src/arena.c src/mempool.c src/slice.c src/dynarr.c
```

## Usage

```c
#include <myclibs/arena.h>
#include <myclibs/slice.h>

struct arena_s arena = {0};
slice_t s = slice_from_literal("hello");
char *copy = (char *)slice_to_cstr(&arena, s);
arena_free(&arena);
```

## Development

Build and run the tests:

```text
cmake -S . -B build -DMYCLIBS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## License

GNU General Public License v3.0. See [LICENSE](LICENSE).
