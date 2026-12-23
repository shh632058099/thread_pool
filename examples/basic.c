#include "thread_pool.h"

#include <pthread.h>
#include <stdio.h>

struct task_data {
    pthread_mutex_t mutex;
    size_t completed;
};

static void count_task(void *opaque)
{
    struct task_data *data = (struct task_data *)opaque;

    (void)pthread_mutex_lock(&data->mutex);
    ++data->completed;
    (void)pthread_mutex_unlock(&data->mutex);
}

int main(void)
{
    enum { TASK_COUNT = 10 };
    struct task_data data = { PTHREAD_MUTEX_INITIALIZER, 0U };
    thread_pool_t *pool = NULL;
    size_t i;

    if (thread_pool_create(&pool, 4U, TASK_COUNT) != THREAD_POOL_OK) {
        (void)fprintf(stderr, "Could not create thread pool.\n");
        (void)pthread_mutex_destroy(&data.mutex);
        return 1;
    }

    for (i = 0U; i < TASK_COUNT; ++i) {
        thread_pool_status_t status = thread_pool_submit(pool, count_task, &data);
        if (status != THREAD_POOL_OK) {
            (void)fprintf(stderr, "Could not submit task: %s.\n",
                          thread_pool_status_string(status));
            thread_pool_destroy(pool);
            (void)pthread_mutex_destroy(&data.mutex);
            return 1;
        }
    }

    /* Destruction drains accepted tasks before returning. */
    thread_pool_destroy(pool);
    (void)printf("Completed %zu tasks.\n", data.completed);
    (void)pthread_mutex_destroy(&data.mutex);
    return data.completed == TASK_COUNT ? 0 : 1;
}
