# Dynamic arrays

`<myclibs/dynarr.h>` provides arena-backed growable arrays. The array variable
is a pointer to the first element; its length and capacity are stored in a
header immediately before the elements.

```c
#include <myclibs/dynarr.h>

struct arena_s arena = {0};
dynarr_t(int) values = nullptr;

dynarr_init(&values, &arena);
dynarr_append(&values, &arena, 10);
dynarr_append(&values, &arena, 20);

int last = dynarr_get_last(&values);
int first = dynarr_pop(&values);

arena_free(&arena);
```

## API

| Macro or function | Description |
| --- | --- |
| `dynarr_t(type)` | Declares the array pointer type. |
| `dynarr_init(&array, arena)` | Allocates the initial 16-element buffer. |
| `dynarr_append(&array, arena, value)` | Appends a value, growing if needed. |
| `dynarr_pop(&array)` | Removes and returns the last value. |
| `dynarr_get_last(&array)` | Returns the last value without removing it. |
| `dynarr_len(array)` | Returns the number of elements. |
| `dynarr_is_empty(array)` | Returns whether the array has no elements. |

## Notes

- All macros except `dynarr_len` and `dynarr_is_empty` take the address of the
  array variable.
- The array must be initialized before appending; misuse aborts.
- Capacity doubles from 16, so indices stay stable only within the current
  arena allocation.
- Elements are aligned for `max_align_t`.
- Popping or reading the last element of an empty array aborts.
