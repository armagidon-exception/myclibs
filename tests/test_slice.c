#include <myclibs/slice.h>

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    struct arena_s arena = {0};

    assert(slice_trim(SLICE_EMPTY).len == 0);
    assert(slice_trim(slice_from_literal("   ")).len == 0);

    slice_t trimmed = slice_trim(slice_from_literal("  hi  "));
    assert(trimmed.len == 2);
    assert(memcmp(trimmed.ptr, "hi", 2) == 0);

    char rendered[16];
    snprintf(rendered, sizeof(rendered), SLICE_FMT, SLICE_ARG(trimmed));
    assert(strcmp(rendered, "hi") == 0);

    assert(slice_remove_prefix(slice_from_literal("abc"), 3).len == 0);
    assert(slice_remove_suffix(slice_from_literal("abc"), 3).len == 0);
    assert(slice_remove_prefix(SLICE_EMPTY, 0).len == 0);
    assert(slice_remove_suffix(SLICE_EMPTY, 0).len == 0);

    assert(slice_substr(slice_from_literal("abc"), 3, 3).len == 0);
    assert(slice_substr(slice_from_literal("abc"), 0, 0).len == 0);

    assert(slice_arenadup(&arena, SLICE_EMPTY).len == 0);

    assert(slice_len(slice_from_literal("abc")) == 3);
    assert(slice_to_integer(slice_from_literal("-42")) == -42);
    assert(slice_to_integer(slice_from_literal("+17x")) == 17);
    assert(slice_to_integer(slice_from_literal("0")) == 0);

    assert(slice_starts_with(slice_from_literal("hello"),
                             slice_from_literal("he")));
    assert(!slice_starts_with(slice_from_literal("he"),
                              slice_from_literal("hello")));
    assert(slice_starts_with(slice_from_literal("hello"), SLICE_EMPTY));

    const char *empty = slice_to_cstr(&arena, SLICE_EMPTY);
    assert(empty != NULL);
    assert(strlen(empty) == 0);

    const char *text = slice_to_cstr(&arena, slice_from_literal("hello"));
    assert(strcmp(text, "hello") == 0);

    arena_free(&arena);
    return 0;
}
