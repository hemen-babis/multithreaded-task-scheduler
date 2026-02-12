#include <iostream>
#include <thread>
#include "../include/TaskScheduler.hpp"

int main() {
    TaskScheduler scheduler(4);

    auto [t1, f1] = scheduler.schedule(
        [] {
            std::cout << "High priority task\n";
            return 10;
        },
        TaskScheduler::Priority::High
    );

    auto [t2, f2] = scheduler.schedule_after(
        std::chrono::milliseconds(500),
        [] {
            std::cout << "Delayed task\n";
            return 20;
        }
    );

    auto [t3, f3] = scheduler.schedule_after(
        std::chrono::milliseconds(200),
        [] {
            std::cout << "Recurring task\n";
            return 0;
        },
        TaskScheduler::Priority::Low,
        true,
        std::chrono::milliseconds(1000)
    );

    std::cout << "Result1: " << f1.get() << std::endl;
    std::cout << "Result2: " << f2.get() << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(3));

    t3.cancel();

    scheduler.shutdown();
}
