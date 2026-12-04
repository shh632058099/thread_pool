#include "thread_pool.h"

#include <pthread.h>
#include <stdio.h>

struct sum_task {
    pthread_mutex_t *mutex;
    long *total;
    long value;
};

static void add_value(void *opaque)
{
    struct sum_task *task = (struct sum_task *)opaque;
    (void)pthread_mutex_lock(task->mutex);
    *task->total += task->value;
    (void)pthread_mutex_unlock(task->mutex);
}

int main(void)
{
    enum { VALUE_COUNT = 100 };
    thread_pool_t *pool = NULL;
    struct sum_task tasks[VALUE_COUNT];
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    long total = 0L;
    size_t i;
    thread_pool_status_t status;

    status = thread_pool_create(&pool, 4U, VALUE_COUNT);
    if (status != THREAD_POOL_OK) {
        (void)fprintf(stderr, "Could not create thread pool: %s\n",
                      thread_pool_status_string(status));
        return 1;
    }

    for (i = 0U; i < VALUE_COUNT; ++i) {
        tasks[i].mutex = &mutex;
        tasks[i].total = &total;
        tasks[i].value = (long)(i + 1U);
        status = thread_pool_submit(pool, add_value, &tasks[i]);
        if (status != THREAD_POOL_OK) {
            (void)fprintf(stderr, "Could not submit task: %s\n",
                          thread_pool_status_string(status));
            thread_pool_destroy(pool);
            (void)pthread_mutex_destroy(&mutex);
            return 1;
        }
    }

    thread_pool_destroy(pool);
    (void)pthread_mutex_destroy(&mutex);
    (void)printf("Sum from 1 to %d: %ld\n", VALUE_COUNT, total);
    return 0;
}
