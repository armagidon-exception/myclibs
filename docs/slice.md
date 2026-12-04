# Byte slices

`<myclibs/slice.h>` defines a non-owning view over bytes:

```c
typedef struct slice_s {
    size_t len;
    const uint8_t *ptr;
} slice_t;
```

```c
#include <myclibs/slice.h>

slice_t text = slice_from_literal("  hello  ");
slice_t word = slice_trim(text);

printf(SLICE_FMT "\n", SLICE_ARG(word));
```

## API

| Function | Description |
| --- | --- |
| `new_slice(len, ptr)` | Creates a slice from a length and pointer. |
| `slice_from_literal(literal)` | Creates a slice from a string literal. |
| `slice_from_cstr(cstr)` | Creates a slice from a null-terminated string. |
| `slice_len`, `slice_at`, `slice_front`, `slice_back` | Length and element access. |
| `slice_trim_left`, `slice_trim_right`, `slice_trim` | Remove whitespace. |
| `slice_remove_prefix`, `slice_remove_suffix`, `slice_substr` | Produce sub-slices. |
| `slice_equal`, `slice_starts_with` | Comparison. |
| `slice_arenadup` | Copies a slice into an arena. |
| `slice_to_cstr` | Copies a slice into a null-terminated arena string. |
| `slice_to_integer` | Parses a signed decimal integer. |

## Notes

- Slices do not own their memory; the backing bytes must outlive the slice.
- Out-of-bounds ranges abort through `myclibs_check`.
- `slice_substr(s, s.len, s.len)` is valid and returns an empty slice.
- Trimming an empty or whitespace-only slice returns an empty slice.
- `slice_starts_with(target, prefix)` takes the target first.
- `slice_to_integer` aborts on an empty slice, on input without digits, and on
  overflow.
- `SLICE_ARG` clamps the length to `INT_MAX` for use with `%.*s`.
