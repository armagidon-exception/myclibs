#pragma once

#include <myclibs/arena.h>

#include <stdbool.h>
#include <stddef.h>

#define DYNARR_INIT_CAPACITY 16
#define dynarr_t(type) type *

typedef struct {
    alignas(max_align_t) size_t size;
    size_t count;
    size_t capacity;
} DynArr__Header_t;

#define dynarr_init(array, arena)                                              \
    dynarr_init_generic((void **)(array), arena, sizeof(**(array)))

#define dynarr_append(array, arena, value)                                     \
    do {                                                                       \
        auto $_$ = value;                                                      \
        dynarr_append_generic((void **)(array), arena, &$_$);                  \
    } while (0)

#define dynarr_pop(array)                                                      \
    (*(typeof(*(array)))dynarr_pop_generic((void **)(array)))

#define dynarr_get_last(array)                                                 \
    (*(typeof(*(array)))dynarr_get_last_generic((void **)(array)))

void dynarr_init_generic(void **array, struct arena_s *arena, size_t size);

void dynarr_append_generic(void **array, struct arena_s *arena, void *value);

void *dynarr_pop_generic(void **array);

void *dynarr_get_last_generic(void **array);

size_t dynarr_len(void *);

bool dynarr_is_empty(void *array);
