#include <iostream>
#include <vector>
#include <string>
#include <deque>
#include <thread>
#include<functional>
#include<mutex>

struct job {
    std::function<void()> fn;
};

/* Naive implementation:
    threads spin, until waiting jobs is non empty. 
    they take that job, execute it and then return
*/

class thread_pool {
public:

    /* Explicit means something like 
        thread_pool pool(10) is allowed, and
        thread_pool pool = 10 is not allowed. 
    */

    explicit thread_pool(int _max_capacity) 
    : max_capacity(_max_capacity) {
    
        for (int _ = 0; _ < max_capacity; _++) {
            threads.emplace_back(thread_pool::thread_task, this);
        }
    }

    void run_function(std::function<void()> fn) {
        waiting_jobs.push_back({fn});
    }

    ~thread_pool() {
        for (auto& t : threads) {
            if (t.joinable()) {
                t.join();
            }
        }
    }

private:

    int max_capacity;
    std::vector<std::thread> threads; 

    /* We need a lock on this, since access can be racy*/
    
    std::deque<job> waiting_jobs {};
    std::mutex waiting_jobs_queue_lock {}; 

    /* If you are waiting for something to be free, subscribe to this cond var.*/
    // std::condition_variable thread_waiter_cv; 
    // std::mutex thread_waiter_lock;

    static void thread_task(thread_pool* tp) {
        job curr_job;
        for (;;) {
            {
                std::lock_guard<std::mutex> guard(tp->waiting_jobs_queue_lock);

                if (tp->waiting_jobs.size() == 0) continue;

                /* In this section, we KNOW that waiting jobs is non empty.
                    We should take the first element, and then POP it from the deque.
                */

                curr_job = tp->waiting_jobs.front();
                tp->waiting_jobs.pop_front();
            }

            /*
                We never use waiting_jobs again, so we can let go of the lock.
                We should now run our function.
            */

            curr_job.fn();
            
            /*
                Now our job has finished, we should simply keep spinning, 
                until we find something else.
            */

        }
    }
    
};

int main () {

    return 0;
}