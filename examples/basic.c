#include "thread_pool.h"

#include <stdio.h>

static void print_message(void *arg)
{
    const char *message = (const char *)arg;
    (void)puts(message);
}

int main(void)
{
    static const char *const messages[] = {
        "Hello from the thread pool!",
        "Tasks run on worker threads.",
        "The pool drains accepted tasks on shutdown."
    };
    thread_pool_t *pool = NULL;
    size_t i;

    if (thread_pool_create(&pool, 2U, 3U) != THREAD_POOL_OK) {
        (void)fprintf(stderr, "Failed to create thread pool.\n");
        return 1;
    }

    for (i = 0U; i < sizeof(messages) / sizeof(messages[0]); ++i) {
        if (thread_pool_submit(pool, print_message, (void *)messages[i]) !=
            THREAD_POOL_OK) {
            (void)fprintf(stderr, "Failed to submit task.\n");
            thread_pool_destroy(pool);
            return 1;
        }
    }

    thread_pool_destroy(pool);
    return 0;
}
