#include "thread_pool.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

struct task_data {
    pthread_mutex_t mutex;
    size_t total;
};

struct task_argument {
    struct task_data *data;
    size_t value;
};

static void add_value(void *opaque)
{
    struct task_argument *argument = (struct task_argument *)opaque;

    (void)pthread_mutex_lock(&argument->data->mutex);
    argument->data->total += argument->value;
    (void)pthread_mutex_unlock(&argument->data->mutex);
}

int main(void)
{
    struct task_data data;
    struct task_argument arguments[10];
    thread_pool_t *pool = NULL;
    size_t i;
    thread_pool_status_t status;

    data.total = 0U;
    if (pthread_mutex_init(&data.mutex, NULL) != 0) {
        (void)fputs("failed to initialize mutex\n", stderr);
        return EXIT_FAILURE;
    }

    status = thread_pool_create(&pool, 4U, 10U);
    if (status != THREAD_POOL_OK) {
        (void)fprintf(stderr, "thread_pool_create: %s\n",
                      thread_pool_status_string(status));
        (void)pthread_mutex_destroy(&data.mutex);
        return EXIT_FAILURE;
    }

    for (i = 0U; i < 10U; ++i) {
        arguments[i].data = &data;
        arguments[i].value = i + 1U;
        status = thread_pool_submit(pool, add_value, &arguments[i]);
        if (status != THREAD_POOL_OK) {
            (void)fprintf(stderr, "thread_pool_submit: %s\n",
                          thread_pool_status_string(status));
            thread_pool_destroy(pool);
            (void)pthread_mutex_destroy(&data.mutex);
            return EXIT_FAILURE;
        }
    }

    thread_pool_destroy(pool);
    (void)pthread_mutex_destroy(&data.mutex);
    (void)printf("Sum of 1 through 10: %zu\n", data.total);
    return EXIT_SUCCESS;
}
