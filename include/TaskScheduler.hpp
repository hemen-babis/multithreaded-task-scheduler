#ifndef TASK_SCHEDULER_HPP
#define TASK_SCHEDULER_HPP

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

class TaskScheduler {
public:
    using Clock = std::chrono::steady_clock;

    enum class Priority {
        High = 0,
        Normal = 1,
        Low = 2
    };

    struct CancelToken {
        std::shared_ptr<std::atomic<bool>> cancelled;
        void cancel() { *cancelled = true; }
        bool is_cancelled() const { return *cancelled; }
    };

    explicit TaskScheduler(size_t thread_count = std::thread::hardware_concurrency());
    ~TaskScheduler();

    void shutdown();

    template<typename F>
    auto schedule(F&& f, Priority p = Priority::Normal);

    template<typename F>
    auto schedule_after(std::chrono::milliseconds delay,
                        F&& f,
                        Priority p = Priority::Normal,
                        bool recurring = false,
                        std::chrono::milliseconds interval = std::chrono::milliseconds(0));

private:
    struct Task {
        Clock::time_point execute_at;
        int priority;
        std::function<void()> func;
        bool recurring;
        std::chrono::milliseconds interval;
        std::shared_ptr<std::atomic<bool>> cancel_flag;
    };

    struct Compare {
        bool operator()(const Task &a, const Task &b) const;
    };

    void worker_loop();

    std::vector<std::thread> workers_;
    std::priority_queue<Task, std::vector<Task>, Compare> tasks_;
    std::mutex mu_;
    std::condition_variable cv_;
    bool stop_;
};

#include "TaskScheduler.tpp"

#endif
