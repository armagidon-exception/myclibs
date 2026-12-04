#pragma once

#include <stddef.h>

#define ARENA_REGION_DEFAULT_SLOTS (8 * 1024)

struct arena_region_s;

struct arena_s {
    struct arena_region_s *start;
    struct arena_region_s *end;
};

void *arena_alloc(struct arena_s *arena, size_t size_bytes);

void *arena_realloc(struct arena_s *arena, void *oldptr, size_t osize,
                    size_t nsize);

void *arena_memdup(struct arena_s *arena, const void *data, size_t size);

void arena_free(struct arena_s *arena);

void arena_reset(struct arena_s *arena);
