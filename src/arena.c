#include <myclibs/arena.h>
#include <myclibs/safety.h>

#include <stdint.h>
#include <string.h>
#include <sys/mman.h>

typedef max_align_t arena_slot_t;

struct arena_region_s {
    struct arena_region_s *next;
    size_t capacity;
    size_t count;
    arena_slot_t data[];
};

static size_t min_size(size_t a, size_t b) { return a < b ? a : b; }

static struct arena_region_s *new_region(size_t capacity) {
    size_t size_bytes =
        sizeof(struct arena_region_s) + (sizeof(arena_slot_t) * capacity);

    struct arena_region_s *region =
        mmap(NULL, size_bytes, PROT_READ | PROT_WRITE,
             MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);

    myclibs_check(region != MAP_FAILED, "Failed to allocate new region");

    region->next = nullptr;
    region->capacity = capacity;
    region->count = 0;
    return region;
}

static void free_region(struct arena_region_s *region) {
    myclibs_check(region, "Region must not be null!");
    size_t size_bytes = sizeof(struct arena_region_s) +
                        (sizeof(arena_slot_t) * region->capacity);
    int ret = munmap(region, size_bytes);
    myclibs_check(ret == 0, "region freeing failed");
}

void *arena_alloc(struct arena_s *arena, size_t size_bytes) {
    myclibs_check(arena, "Arena must not be null");
    myclibs_check(size_bytes, "Size must be positive");
    myclibs_check(size_bytes <= SIZE_MAX - (sizeof(arena_slot_t) - 1),
                  "Size is too large");

    size_t required_slots =
        (size_bytes + sizeof(arena_slot_t) - 1) / sizeof(arena_slot_t);

    if (!arena->start) {
        myclibs_check(!arena->end, "Start is null but end isn't");
        size_t capacity = ARENA_REGION_DEFAULT_SLOTS;
        if (capacity < required_slots)
            capacity = required_slots;
        arena->start = arena->end = new_region(capacity);
    } else {
        while (arena->end->next &&
               arena->end->capacity - arena->end->count < required_slots) {
            arena->end = arena->end->next;
        }

        if (arena->end->capacity - arena->end->count < required_slots) {
            myclibs_check(!arena->end->next,
                          "Last arena region must not have a next");
            size_t capacity = ARENA_REGION_DEFAULT_SLOTS;
            if (capacity < required_slots)
                capacity = required_slots;
            arena->end->next = new_region(capacity);
            arena->end = arena->end->next;
        }
    }

    void *result = &arena->end->data[arena->end->count];
    arena->end->count += required_slots;
    return result;
}

void *arena_memdup(struct arena_s *arena, const void *data, size_t size) {
    myclibs_check(arena, "Arena must not be null");
    myclibs_check(data || !size, "data must not be null");

    if (!size) {
        return nullptr;
    }

    void *mem = arena_alloc(arena, size);
    if (mem == nullptr) {
        return nullptr;
    }
    return memcpy(mem, data, size);
}

void arena_free(struct arena_s *arena) {
    myclibs_check(arena, "Arena must not be null");

    for (struct arena_region_s *current = arena->start, *next; current;
         current = next) {
        next = current->next;
        free_region(current);
    }

    arena->start = nullptr;
    arena->end = nullptr;
}

void arena_reset(struct arena_s *arena) {
    myclibs_check(arena, "Arena must not be null");

    for (struct arena_region_s *current = arena->start; current;
         current = current->next) {
        current->count = 0;
    }
    arena->end = arena->start;
}

void *arena_realloc(struct arena_s *arena, void *oldptr, size_t osize,
                    size_t nsize) {
    myclibs_check(arena, "Arena must not be null");
    myclibs_check(!oldptr || osize, "Old size must be positive");

    if (!nsize) {
        return nullptr;
    }

    if (!oldptr) {
        return arena_alloc(arena, nsize);
    }

    void *mem = arena_alloc(arena, nsize);
    if (mem == nullptr) {
        return nullptr;
    }
    return memcpy(mem, oldptr, min_size(osize, nsize));
}
