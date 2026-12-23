#include "thread_pool.h"

#include <cstdlib>

int main()
{
    thread_pool_t *pool = nullptr;
    int task_ran = 0;

    if (thread_pool_create(&pool, 1U, 1U) != THREAD_POOL_OK) {
        return EXIT_FAILURE;
    }

    const thread_pool_status_t status = thread_pool_submit(
        pool,
        [](void *arg) { *static_cast<int *>(arg) = 1; },
        &task_ran);
    thread_pool_destroy(pool);

    return status == THREAD_POOL_OK && task_ran == 1
        ? EXIT_SUCCESS
        : EXIT_FAILURE;
}
