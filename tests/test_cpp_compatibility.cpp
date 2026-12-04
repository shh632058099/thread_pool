#include "thread_pool.h"

#include <cstdlib>

static void no_op(void *opaque)
{
    (void)opaque;
}

int main()
{
    thread_pool_t *pool = NULL;

    if (thread_pool_create(&pool, 1U, 1U) != THREAD_POOL_OK) {
        return EXIT_FAILURE;
    }
    if (thread_pool_submit(pool, no_op, NULL) != THREAD_POOL_OK) {
        thread_pool_destroy(pool);
        return EXIT_FAILURE;
    }
    thread_pool_destroy(pool);
    return EXIT_SUCCESS;
}
