#include <myclibs/dynarr.h>

#include <assert.h>
#include <stdint.h>

int main(void) {
    struct arena_s arena = {0};

    dynarr_t(int) values = nullptr;
    dynarr_init(&values, &arena);

    for (int i = 0; i < 100; i++) {
        dynarr_append(&values, &arena, i);
    }

    assert(dynarr_len(values) == 100);
    for (int i = 0; i < 100; i++) {
        assert(values[i] == i);
    }

    assert(dynarr_get_last(&values) == 99);
    assert(dynarr_pop(&values) == 99);
    assert(dynarr_len(values) == 99);
    assert(dynarr_get_last(&values) == 98);

    dynarr_t(long double) aligned = nullptr;
    dynarr_init(&aligned, &arena);
    dynarr_append(&aligned, &arena, (long double)1.0);
    assert((uintptr_t)aligned % alignof(max_align_t) == 0);

    arena_free(&arena);
    return 0;
}
