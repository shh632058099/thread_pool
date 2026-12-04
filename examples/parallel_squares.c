#include "thread_pool.h"

#include <stdio.h>
#include <stdlib.h>

struct square_task {
    size_t input;
    size_t *results;
};

static void calculate_square(void *opaque)
{
    struct square_task *task = (struct square_task *)opaque;
    task->results[task->input] = task->input * task->input;
}

int main(void)
{
    enum { TASK_COUNT = 16 };
    size_t results[TASK_COUNT];
    struct square_task tasks[TASK_COUNT];
    thread_pool_t *pool = NULL;
    thread_pool_status_t status;
    size_t i;

    status = thread_pool_create(&pool, 4U, TASK_COUNT);
    if (status != THREAD_POOL_OK) {
        (void)fprintf(stderr, "could not create thread pool: %s\n",
                      thread_pool_status_string(status));
        return EXIT_FAILURE;
    }

    for (i = 0U; i < TASK_COUNT; ++i) {
        tasks[i].input = i;
        tasks[i].results = results;
        status = thread_pool_submit(pool, calculate_square, &tasks[i]);
        if (status != THREAD_POOL_OK) {
            (void)fprintf(stderr, "could not submit task %lu: %s\n",
                          (unsigned long)i, thread_pool_status_string(status));
            thread_pool_destroy(pool);
            return EXIT_FAILURE;
        }
    }

    /* Destruction drains accepted tasks before results are read. */
    thread_pool_destroy(pool);

    for (i = 0U; i < TASK_COUNT; ++i) {
        (void)printf("%lu squared = %lu\n",
                     (unsigned long)i, (unsigned long)results[i]);
    }
    return EXIT_SUCCESS;
}
