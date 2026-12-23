#include "thread_pool.h"

int main()
{
    thread_pool_t *pool = nullptr;
    const thread_pool_status_t status = thread_pool_create(&pool, 1U, 1U);
    if (status != THREAD_POOL_OK) {
        return 1;
    }
    thread_pool_destroy(pool);
    return 0;
}
