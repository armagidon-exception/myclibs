# Memory pool

`<myclibs/mempool.h>` provides a fixed-size block pool built on an arena.
Destroyed blocks are kept on a free list and handed out again by
`mempool_create`.

```c
#include <myclibs/mempool.h>

struct mempool_s pool = new_mempool(int);

int *value = mempool_create(&pool);
*value = 42;
mempool_destroy(&pool, value);

int *reused = mempool_create(&pool);
mempool_free(&pool);
```

## API

| Function | Description |
| --- | --- |
| `new_mempool(type)` | Creates a pool for blocks of `type`. |
| `mempool_create(pool)` | Returns a block, reusing a freed one when available. |
| `mempool_destroy(pool, block)` | Returns a block to the free list. |
| `mempool_free(pool)` | Releases the underlying arena. |

## Notes

- The pool's `data_size` must be non-zero; `new_mempool` sets it correctly.
- Blocks are at least as large as a pointer so the free list can be stored
  inside them.
- In debug builds, destroying a block that is already free aborts.
- `mempool_free` invalidates every block in the pool.
