#include "thread_pool.h"

#include <atomic>

static void increment(void *opaque)
{
    std::atomic<int> *value = static_cast<std::atomic<int> *>(opaque);
    ++(*value);
}

int main()
{
    thread_pool_t *pool = nullptr;
    std::atomic<int> value(0);

    if (thread_pool_create(&pool, 2U, 4U) != THREAD_POOL_OK) {
        return 1;
    }
    if (thread_pool_submit(pool, increment, &value) != THREAD_POOL_OK) {
        thread_pool_destroy(pool);
        return 1;
    }
    thread_pool_destroy(pool);
    return value.load() == 1 ? 0 : 1;
}
