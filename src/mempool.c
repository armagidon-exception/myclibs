#include <myclibs/mempool.h>
#include <myclibs/safety.h>

struct mempool_block_s {
    struct mempool_block_s *next;
};

void *mempool_create(struct mempool_s *pool) {
    myclibs_check(pool, "Pool must not be null");
    myclibs_check(pool->data_size, "Pool data size must be positive");

    if (pool->free_list) {
        struct mempool_block_s *block = pool->free_list;
        pool->free_list = block->next;
        return block;
    }

    size_t min_block_size = sizeof(struct mempool_block_s);
    size_t block_size =
        pool->data_size > min_block_size ? pool->data_size : min_block_size;

    return arena_alloc(&pool->arena, block_size);
}

void mempool_destroy(struct mempool_s *pool, void *data) {
    myclibs_check(pool, "Pool must not be null");
    myclibs_check(data, "Block must not be null");

    struct mempool_block_s *block = data;

#ifndef NDEBUG
    for (struct mempool_block_s *current = pool->free_list; current;
         current = current->next) {
        myclibs_check(current != block, "Block is already free");
    }
#endif

    block->next = pool->free_list;
    pool->free_list = block;
}

void mempool_free(struct mempool_s *pool) {
    myclibs_check(pool, "Pool must not be null");
    arena_free(&pool->arena);
    pool->free_list = nullptr;
}
