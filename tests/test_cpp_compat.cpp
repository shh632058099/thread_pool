#include "thread_pool.h"

static void noop(void *) {}

int main()
{
    thread_pool_t *pool = nullptr;
    if (thread_pool_create(&pool, 1U, 1U) != THREAD_POOL_OK) {
        return 1;
    }
    if (thread_pool_submit(pool, noop, nullptr) != THREAD_POOL_OK) {
        thread_pool_destroy(pool);
        return 1;
    }
    thread_pool_destroy(pool);
    return 0;
}
