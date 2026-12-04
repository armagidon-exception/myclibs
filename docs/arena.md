# Arena allocator

`<myclibs/arena.h>` implements a bump allocator backed by `mmap` regions. Memory
is released all at once with `arena_free`, or reused from the start with
`arena_reset`. Individual allocations cannot be freed.

```c
#include <myclibs/arena.h>

struct arena_s arena = {0};

char *copy = arena_memdup(&arena, "hello", 5);
void *buffer = arena_alloc(&arena, 128);
void *grown = arena_realloc(&arena, buffer, 128, 256);

arena_reset(&arena);
arena_free(&arena);
```

## API

| Function | Description |
| --- | --- |
| `arena_alloc(arena, size)` | Allocates `size` bytes aligned for `max_align_t`. |
| `arena_realloc(arena, ptr, old_size, new_size)` | Allocates a new block and copies `min(old_size, new_size)` bytes. |
| `arena_memdup(arena, data, size)` | Copies `size` bytes into the arena. |
| `arena_reset(arena)` | Marks every region empty; existing pointers become invalid. |
| `arena_free(arena)` | Unmaps all regions and resets the arena. |

## Notes

- An arena must be zero-initialized before first use.
- Zero-size requests are rejected by `arena_alloc`; `arena_memdup` and
  `arena_realloc` return `NULL` when the requested size is zero.
- `arena_realloc` never grows in place; the old block stays in the arena.
- Arenas are not thread-safe.
