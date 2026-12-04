# C99 Thread Pool

A small POSIX-pthreads thread pool with a bounded, non-blocking submission queue.
The library is implemented in C99 and built with CMake. Its public header also
supports C++ callers through C linkage.

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/thread_pool_example
```

Set `THREAD_POOL_BUILD_EXAMPLES=OFF` to omit the example or
`THREAD_POOL_BUILD_TESTS=OFF` to omit both unit and C++ compatibility tests.

## API

Include `thread_pool.h` and link the `thread_pool` CMake target (which links
`Threads::Threads`).

- `thread_pool_create(&pool, worker_count, queue_capacity)` creates the pool;
  both values must be greater than zero.
- `thread_pool_submit(pool, function, arg)` enqueues a task without waiting for
  queue capacity. It returns `THREAD_POOL_QUEUE_FULL` if pending work fills the
  bounded queue. A task already picked up by a worker is no longer pending.
- `thread_pool_pending(pool)` returns the number of queued (not currently
  executing) tasks.
- `thread_pool_destroy(pool)` rejects new submissions, drains pending tasks,
  joins workers, and frees resources. Do not call concurrently with other API
  calls or from one of the pool's worker callbacks.

The pool does not own task arguments: keep each `arg` alive until its callback
has finished. Multiple worker callbacks can run at the same time, so synchronize
shared mutable state in callbacks (for example, with a mutex or atomic type).
The pool drains all accepted work at shutdown, making `thread_pool_destroy()` a
simple way to wait for callbacks before releasing their arguments. See
[`examples/basic.c`](examples/basic.c) for a complete C example.

C++ programs can include `thread_pool.h` and link the same CMake target. The
header declares the API with C linkage, and the C++ compatibility test verifies
that a C++ caller can link against the C implementation.

Status results are defined by `thread_pool_status_t`; use
`thread_pool_status_string()` for a readable description.
