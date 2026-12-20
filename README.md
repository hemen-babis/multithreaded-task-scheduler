# High-Performance Multithreaded Task Scheduler

A task scheduler implemented in C++20 that manages concurrent task execution using a fixed-size thread pool. The project explores multithreading, asynchronous programming, task scheduling, and thread synchronization.

## Features

- Fixed-size thread pool
- Priority-based task scheduling
- Delayed task execution
- Asynchronous result handling using futures
- Task cancellation
- Thread-safe resource management

## Technical Implementation

### Thread Pool
Worker threads are reused to execute submitted tasks, reducing the overhead of creating a new thread for each task.

### Task Scheduling
Tasks are organized based on priority and scheduled execution time.

### Thread Synchronization
Mutexes, atomic operations, and condition variables coordinate concurrent tasks and protect shared resources.

### Asynchronous Execution
Futures provide access to asynchronous task results, while cancellation tokens allow tasks to be canceled.

### Performance Considerations
Critical sections are kept small to minimize lock contention. Condition variables are used to avoid unnecessary busy waiting.

## Technologies

- C++20
- C++ Standard Library
- Multithreading
- Concurrent Programming
- Synchronization Primitives

## Concepts Explored

- Thread pool architecture
- Race conditions and thread safety
- Priority queues
- Asynchronous programming
- Resource management
- Lock contention
- Scheduling algorithms

## Future Improvements

- Performance benchmarking
- Dynamic thread pool sizing
- Work-stealing scheduling
- Additional concurrency and stress tests
- Runtime performance monitoring

## Author

Hemen Babis

- [GitHub](https://github.com/hemen-babis)
- [LinkedIn](https://linkedin.com/in/hemen-babis)
- [Portfolio](https://hemenbabis.com)
