#include "thread_pool.h"

#include <atomic>
#include <cstdio>

namespace {

void increment(void *opaque)
{
    std::atomic<int> *count = static_cast<std::atomic<int> *>(opaque);
    count->fetch_add(1, std::memory_order_relaxed);
}

} // namespace

int main()
{
    constexpr int task_count = 32;
    std::atomic<int> count{0};
    thread_pool_t *pool = nullptr;

    if (thread_pool_create(&pool, 2U, task_count) != THREAD_POOL_OK) {
        std::fputs("Failed to create thread pool.\n", stderr);
        return 1;
    }

    for (int i = 0; i < task_count; ++i) {
        if (thread_pool_submit(pool, increment, &count) != THREAD_POOL_OK) {
            std::fputs("Failed to submit task.\n", stderr);
            thread_pool_destroy(pool);
            return 1;
        }
    }

    thread_pool_destroy(pool);
    if (count.load(std::memory_order_relaxed) != task_count) {
        std::fputs("Not all tasks completed.\n", stderr);
        return 1;
    }

    std::puts("C++ thread pool example completed all tasks.");
    return 0;
}
