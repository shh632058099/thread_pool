#include "thread_pool.h"

#include <cstdlib>

static void noop(void *)
{
}

int main()
{
    thread_pool_t *pool = NULL;
    if (thread_pool_create(&pool, 2U, 4U) != THREAD_POOL_OK) {
        return EXIT_FAILURE;
    }
    if (thread_pool_submit(pool, noop, NULL) != THREAD_POOL_OK) {
        thread_pool_destroy(pool);
        return EXIT_FAILURE;
    }
    thread_pool_destroy(pool);
    return EXIT_SUCCESS;
}
