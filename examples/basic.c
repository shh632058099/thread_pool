#include "thread_pool.h"

#include <stdio.h>
#include <stdlib.h>

struct task_data {
    size_t value;
};

static void print_task(void *opaque)
{
    const struct task_data *task = (const struct task_data *)opaque;
    (void)printf("processing task %lu\n", (unsigned long)task->value);
}

int main(void)
{
    enum { TASK_COUNT = 8 };
    thread_pool_t *pool = NULL;
    struct task_data tasks[TASK_COUNT];
    size_t i;
    thread_pool_status_t status;

    status = thread_pool_create(&pool, 2U, TASK_COUNT);
    if (status != THREAD_POOL_OK) {
        (void)fprintf(stderr, "could not create thread pool: %s\n",
                      thread_pool_status_string(status));
        return EXIT_FAILURE;
    }

    for (i = 0U; i < TASK_COUNT; ++i) {
        tasks[i].value = i;
        status = thread_pool_submit(pool, print_task, &tasks[i]);
        if (status != THREAD_POOL_OK) {
            (void)fprintf(stderr, "could not submit task %lu: %s\n",
                          (unsigned long)i, thread_pool_status_string(status));
            thread_pool_destroy(pool);
            return EXIT_FAILURE;
        }
    }

    /* Destruction waits for accepted callbacks before tasks goes out of scope. */
    thread_pool_destroy(pool);
    return EXIT_SUCCESS;
}
