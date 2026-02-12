#pragma once

template<typename F>
auto TaskScheduler::schedule(F&& f, Priority p) {
    return schedule_after(std::chrono::milliseconds(0),
                          std::forward<F>(f),
                          p,
                          false,
                          std::chrono::milliseconds(0));
}

template<typename F>
auto TaskScheduler::schedule_after(std::chrono::milliseconds delay,
                                    F&& f,
                                    Priority p,
                                    bool recurring,
                                    std::chrono::milliseconds interval)
{
    using ReturnType = decltype(f());

    auto token = std::make_shared<std::atomic<bool>>(false);

    auto packaged = std::make_shared<std::packaged_task<ReturnType()>>(
        [f, token]() {
            if (*token)
                throw std::runtime_error("Task Cancelled");
            return f();
        });

    Task task{
        Clock::now() + delay,
        static_cast<int>(p),
        [packaged]() { (*packaged)(); },
        recurring,
        interval,
        token
    };

    {
        std::lock_guard<std::mutex> lock(mu_);
        tasks_.push(task);
    }

    cv_.notify_one();

    return std::pair{
        CancelToken{token},
        packaged->get_future()
    };
}
