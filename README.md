# C99 Thread Pool

A small POSIX-pthreads thread pool with a bounded, non-blocking submission queue.
The project uses C99 and CMake.

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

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
has finished. The pool drains all accepted work at shutdown.

## Example

The `thread_pool_parallel_squares` target demonstrates submitting independent
tasks with per-task arguments and reading results after shutdown has drained
the queue. It is built by default and can be run with:

```sh
./build/thread_pool_parallel_squares
```

The bounded queue is non-blocking: if `thread_pool_submit()` returns
`THREAD_POOL_QUEUE_FULL`, the caller can retry later, process work inline, or
discard/defer the task according to the application's policy. The library does
not impose a scheduling policy beyond accepting or rejecting each submission.

## C++ compatibility

The public header can be included from C++: its declarations use C linkage so a
C++ application can link against the C library. When a C++ compiler is
available, the default test configuration builds and runs a small C++
compile/link compatibility test. To build only the library and avoid optional
examples or tests, configure with `-DTHREAD_POOL_BUILD_EXAMPLES=OFF` and
`-DTHREAD_POOL_BUILD_TESTS=OFF`.

Status results are defined by `thread_pool_status_t`; use
`thread_pool_status_string()` for a readable description.
