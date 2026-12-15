#pragma once

#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>
#include <condition_variable>

struct job {
    std::function<void()> fn;
};

class thread_pool {
public:
    explicit thread_pool(int max_capacity);

    template <typename F, typename... Args>
    void run_function(F &&fn, Args &&...args)
    {
        using task_type = std::tuple<std::decay_t<F>, std::decay_t<Args>...>;
        auto task = std::make_shared<task_type>(
            std::forward<F>(fn), std::forward<Args>(args)...);

        enqueue_job([task]() mutable
                    {
                        std::apply(
                            [](auto &&callable, auto &&...params)
                            {
                                std::invoke(
                                    std::forward<decltype(callable)>(callable),
                                    std::forward<decltype(params)>(params)...);
                            },
                            std::move(*task));
                    });
    }

    void shut_down();
    ~thread_pool();

private:
    void enqueue_job(std::function<void()> fn);

    int max_capacity;
    std::vector<std::thread> threads; 

    /* We need a lock on this, since access can be racy*/
    
    std::deque<job> waiting_jobs {};

    std::mutex waiting_jobs_queue_lock{};
    std::condition_variable waiting_jobs_cv{};
    std::mutex shutdown_lock{};

    bool shutting_down{};

    /* If you are waiting for something to be free, subscribe to this cond var.*/
    // std::condition_variable thread_waiter_cv; 
    // std::mutex thread_waiter_lock;

    static void thread_task(thread_pool* tp);
};