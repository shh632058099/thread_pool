#include "thread_pool.h"

#include <stdio.h>
#include <stdlib.h>

struct task_data {
    int value;
};

static void print_task(void *opaque)
{
    const struct task_data *task = (const struct task_data *)opaque;
    (void)printf("task value: %d\n", task->value);
}

int main(void)
{
    thread_pool_t *pool = NULL;
    struct task_data tasks[] = { { 1 }, { 2 }, { 3 } };
    size_t i;
    thread_pool_status_t status;

    status = thread_pool_create(&pool, 2U, 3U);
    if (status != THREAD_POOL_OK) {
        (void)fprintf(stderr, "could not create thread pool: %s\n",
                      thread_pool_status_string(status));
        return EXIT_FAILURE;
    }

    for (i = 0U; i < sizeof(tasks) / sizeof(tasks[0]); ++i) {
        status = thread_pool_submit(pool, print_task, &tasks[i]);
        if (status != THREAD_POOL_OK) {
            (void)fprintf(stderr, "could not submit task: %s\n",
                          thread_pool_status_string(status));
            thread_pool_destroy(pool);
            return EXIT_FAILURE;
        }
    }

    thread_pool_destroy(pool);
    return EXIT_SUCCESS;
}
