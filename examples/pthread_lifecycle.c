#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

struct worker_args {
    pthread_mutex_t *mutex;
    unsigned int *total;
    unsigned int increments;
};

static void *count_in_worker(void *opaque)
{
    struct worker_args *args = (struct worker_args *)opaque;
    unsigned int i;

    for (i = 0U; i < args->increments; ++i) {
        (void)pthread_mutex_lock(args->mutex);
        ++*args->total;
        (void)pthread_mutex_unlock(args->mutex);
    }

    return NULL;
}

int main(void)
{
    enum { WORKER_COUNT = 4 };
    pthread_t workers[WORKER_COUNT];
    struct worker_args args[WORKER_COUNT];
    pthread_mutex_t mutex;
    unsigned int total = 0U;
    size_t workers_started = 0U;
    size_t i;
    int result = EXIT_SUCCESS;

    if (pthread_mutex_init(&mutex, NULL) != 0) {
        (void)fprintf(stderr, "pthread_mutex_init failed\n");
        return EXIT_FAILURE;
    }

    for (i = 0U; i < WORKER_COUNT; ++i) {
        args[i].mutex = &mutex;
        args[i].total = &total;
        args[i].increments = 100000U;
        if (pthread_create(&workers[i], NULL, count_in_worker, &args[i]) != 0) {
            (void)fprintf(stderr, "pthread_create failed for worker %lu\n",
                          (unsigned long)i);
            result = EXIT_FAILURE;
            break;
        }
        ++workers_started;
    }

    for (i = 0U; i < workers_started; ++i) {
        if (pthread_join(workers[i], NULL) != 0) {
            (void)fprintf(stderr, "pthread_join failed for worker %lu\n",
                          (unsigned long)i);
            result = EXIT_FAILURE;
        }
    }

    if (pthread_mutex_destroy(&mutex) != 0) {
        (void)fprintf(stderr, "pthread_mutex_destroy failed\n");
        result = EXIT_FAILURE;
    }

    if (result == EXIT_SUCCESS) {
        (void)printf("All %u increments completed; total = %u.\n",
                     WORKER_COUNT * 100000U, total);
    }
    return result;
}
