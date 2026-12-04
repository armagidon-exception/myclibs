#include <myclibs/dynarr.h>
#include <myclibs/safety.h>

#include <stdint.h>
#include <string.h>

void dynarr_init_generic(void **array, struct arena_s *arena, size_t size) {
    myclibs_check(array, "Array must not be null");
    myclibs_check(arena, "Arena must not be null");
    myclibs_check(size, "Element size must be positive");

    if (*array) {
        DynArr__Header_t *header = ((DynArr__Header_t *)*array) - 1;
        myclibs_check(header->size == size,
                      "Array is already initialized with a different size");
        return;
    }

    myclibs_check(size <= (SIZE_MAX - sizeof(DynArr__Header_t)) /
                              DYNARR_INIT_CAPACITY,
                  "Element size is too large");

    size_t initial_size =
        sizeof(DynArr__Header_t) + (size * DYNARR_INIT_CAPACITY);

    DynArr__Header_t *new_header = arena_alloc(arena, initial_size);
    new_header->capacity = DYNARR_INIT_CAPACITY;
    new_header->size = size;
    new_header->count = 0;

    *array = new_header + 1;
}

void dynarr_append_generic(void **array, struct arena_s *arena, void *value) {
    myclibs_check(array, "Array must not be null");
    myclibs_check(*array, "Dynamic array is not initialized");
    myclibs_check(arena, "Arena must not be null");
    myclibs_check(value, "Value must not be null");

    DynArr__Header_t *header = ((DynArr__Header_t *)*array) - 1;

    if (header->count == header->capacity) {
        myclibs_check(header->capacity <= SIZE_MAX / 2,
                      "Dynamic array capacity overflow");
        size_t new_capacity = header->capacity * 2;
        myclibs_check(header->size <=
                          (SIZE_MAX - sizeof(DynArr__Header_t)) / new_capacity,
                      "Dynamic array size overflow");

        size_t old_size =
            sizeof(DynArr__Header_t) + header->size * header->capacity;
        size_t new_size =
            sizeof(DynArr__Header_t) + header->size * new_capacity;

        header->capacity = new_capacity;
        header = arena_realloc(arena, header, old_size, new_size);
        *array = header + 1;
    }

    unsigned char *slot =
        (unsigned char *)*array + header->count * header->size;
    memcpy(slot, value, header->size);
    header->count++;
}

size_t dynarr_len(void *array) {
    if (!array) {
        return 0;
    }

    DynArr__Header_t *header = ((DynArr__Header_t *)array) - 1;
    return header->count;
}

void *dynarr_pop_generic(void **array) {
    myclibs_check(array, "Array must not be null");
    myclibs_check(*array, "Dynamic array is not initialized");

    DynArr__Header_t *header = ((DynArr__Header_t *)*array) - 1;
    myclibs_check(header->count, "Cannot pop from an empty dynamic array");

    header->count--;
    return (unsigned char *)*array + header->count * header->size;
}

void *dynarr_get_last_generic(void **array) {
    myclibs_check(array, "Array must not be null");
    myclibs_check(*array, "Dynamic array is not initialized");

    DynArr__Header_t *header = ((DynArr__Header_t *)*array) - 1;
    myclibs_check(header->count, "Dynamic array is empty");

    return (unsigned char *)*array + (header->count - 1) * header->size;
}

bool dynarr_is_empty(void *array) { return !dynarr_len(array); }
