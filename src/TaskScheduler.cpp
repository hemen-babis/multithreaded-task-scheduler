#include "../include/TaskScheduler.hpp"

TaskScheduler::TaskScheduler(size_t thread_count)
    : stop_(false)
{
    if (thread_count == 0)
        thread_count = 1;

    for (size_t i = 0; i < thread_count; ++i) {
        workers_.emplace_back([this] { worker_loop(); });
    }
}

TaskScheduler::~TaskScheduler() {
    shutdown();
}

void TaskScheduler::shutdown() {
    {
        std::unique_lock<std::mutex> lock(mu_);
        stop_ = true;
    }

    cv_.notify_all();

    for (auto &w : workers_) {
        if (w.joinable())
            w.join();
    }
}

bool TaskScheduler::Compare::operator()(const Task &a, const Task &b) const {
    if (a.execute_at != b.execute_at)
        return a.execute_at > b.execute_at;
    return a.priority > b.priority;
}

void TaskScheduler::worker_loop() {
    while (true) {
        Task current;

        {
            std::unique_lock<std::mutex> lock(mu_);

            cv_.wait(lock, [this] {
                return stop_ || !tasks_.empty();
            });

            if (stop_ && tasks_.empty())
                return;

            current = tasks_.top();

            if (current.execute_at > Clock::now()) {
                cv_.wait_until(lock, current.execute_at);
                continue;
            }

            tasks_.pop();
        }

        if (!*(current.cancel_flag)) {
            try {
                current.func();
            } catch (...) {}
        }

        if (current.recurring && !*(current.cancel_flag)) {
            current.execute_at = Clock::now() + current.interval;

            std::lock_guard<std::mutex> lock(mu_);
            tasks_.push(current);
            cv_.notify_one();
        }
    }
}
