#pragma once

#include <deque>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

struct job {
    std::function<void()> fn;
};

class thread_pool {
public:
    explicit thread_pool(int max_capacity);
    void run_function(std::function<void()> fn);
    ~thread_pool();

private:
    int max_capacity;
    std::vector<std::thread> threads; 

    /* We need a lock on this, since access can be racy*/
    
    std::deque<job> waiting_jobs {};
    std::mutex waiting_jobs_queue_lock {}; 

    /* If you are waiting for something to be free, subscribe to this cond var.*/
    // std::condition_variable thread_waiter_cv; 
    // std::mutex thread_waiter_lock;

    static void thread_task(thread_pool* tp);
};