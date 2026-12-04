#include "thread_pool.h"

#include <atomic>
#include <cstdlib>

namespace {

void increment(void *opaque)
{
    std::atomic<int> *value = static_cast<std::atomic<int> *>(opaque);
    value->fetch_add(1, std::memory_order_relaxed);
}

} // namespace

int main()
{
    thread_pool_t *pool = nullptr;
    std::atomic<int> value(0);

    if (thread_pool_create(&pool, 2U, 4U) != THREAD_POOL_OK) {
        return EXIT_FAILURE;
    }
    for (int i = 0; i < 4; ++i) {
        if (thread_pool_submit(pool, increment, &value) != THREAD_POOL_OK) {
            thread_pool_destroy(pool);
            return EXIT_FAILURE;
        }
    }

    thread_pool_destroy(pool);
    return value.load(std::memory_order_relaxed) == 4
               ? EXIT_SUCCESS
               : EXIT_FAILURE;
}
