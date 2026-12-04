#pragma once

#include <myclibs/arena.h>

struct mempool_block_s;

struct mempool_s {
    struct arena_s arena;
    struct mempool_block_s *free_list;
    size_t data_size;
};

#define new_mempool(type)                                                      \
    ({                                                                         \
        (struct mempool_s){                                                    \
            .arena = {0},                                                      \
            .free_list = nullptr,                                              \
            .data_size = sizeof(type),                                         \
        };                                                                     \
    })

void *mempool_create(struct mempool_s *pool);
void mempool_destroy(struct mempool_s *pool, void *block);
void mempool_free(struct mempool_s *pool);
