#include <myclibs/arena.h>

#include <assert.h>
#include <stddef.h>
#include <string.h>

int main(void) {
    struct arena_s arena = {0};

    void *a = arena_alloc(&arena, 1);
    void *b = arena_alloc(&arena, 1);
    assert(a != b);
    assert((char *)b - (char *)a == (ptrdiff_t)sizeof(max_align_t));

    char *copy = arena_memdup(&arena, "abc", 3);
    assert(copy != NULL);
    assert(memcmp(copy, "abc", 3) == 0);

    char *grown = arena_realloc(&arena, copy, 3, 8);
    assert(grown != NULL);
    assert(memcmp(grown, "abc", 3) == 0);

    assert(arena_realloc(&arena, grown, 8, 0) == NULL);
    assert(arena_memdup(&arena, "", 0) == NULL);

    arena_reset(&arena);
    void *again = arena_alloc(&arena, 1);
    assert(again == a);

    arena_free(&arena);
    assert(arena.start == NULL);
    assert(arena.end == NULL);

    return 0;
}
