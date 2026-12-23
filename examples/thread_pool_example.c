#include "thread_pool.h"

#include <stdio.h>

static void print_task(void *arg)
{
    const int task_number = *(const int *)arg;
    (void)printf("task %d completed\n", task_number);
}

int main(void)
{
    int task_numbers[] = { 1, 2, 3, 4, 5 };
    const size_t task_count = sizeof(task_numbers) / sizeof(task_numbers[0]);
    thread_pool_t *pool = NULL;
    size_t i;
    thread_pool_status_t status;

    status = thread_pool_create(&pool, 2U, task_count);
    if (status != THREAD_POOL_OK) {
        (void)fprintf(stderr, "could not create pool: %s\n",
                      thread_pool_status_string(status));
        return 1;
    }

    for (i = 0U; i < task_count; ++i) {
        status = thread_pool_submit(pool, print_task, &task_numbers[i]);
        if (status != THREAD_POOL_OK) {
            (void)fprintf(stderr, "could not submit task: %s\n",
                          thread_pool_status_string(status));
            thread_pool_destroy(pool);
            return 1;
        }
    }

    /* Destroy drains accepted work and joins the workers. */
    thread_pool_destroy(pool);
    return 0;
}
