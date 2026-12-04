#include <myclibs/mempool.h>

#include <assert.h>

int main(void) {
    struct mempool_s pool = new_mempool(int);

    void *a = mempool_create(&pool);
    void *b = mempool_create(&pool);
    assert(a != NULL);
    assert(b != NULL);
    assert(a != b);

    mempool_destroy(&pool, a);
    assert(mempool_create(&pool) == a);

    mempool_destroy(&pool, b);
    mempool_destroy(&pool, a);
    assert(mempool_create(&pool) == a);

    mempool_free(&pool);
    assert(pool.free_list == NULL);

    void *after = mempool_create(&pool);
    assert(after != NULL);
    mempool_free(&pool);

    return 0;
}
