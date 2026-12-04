# Changelog

## 0.1.0 - 2026-12-04

Initial release.

### Added

- Arena allocator in `<myclibs/arena.h>`.
- Fixed-size memory pool in `<myclibs/mempool.h>`.
- Non-owning byte slices in `<myclibs/slice.h>`.
- Growable arrays in `<myclibs/dynarr.h>`.
- `myclibs_check()` assertion macro in `<myclibs/safety.h>`.
- CMake build with C23 and POSIX compiler requirements.
- Unit tests for all four modules.
- `wordcount` example.

### Fixed

- Arena allocations reuse the current region instead of mapping a new one per
  call.
- Arena realloc allocates the requested size rather than the copied size.
- Dynamic arrays grow correctly and preserve existing elements.
- Slice trimming and zero-length substring operations no longer abort.
- Memory pool blocks are reused through the free list, and freeing the pool
  clears the list.
