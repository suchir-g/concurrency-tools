#include <thread-pool.hpp>
#include <stdexcept>
#include <utility>

/* Naive implementation:
    threads spin, until waiting jobs is non empty.
    they take that job, execute it and then return
*/

thread_pool::thread_pool(int _max_capacity)
    : max_capacity(_max_capacity)
{
    if (max_capacity <= 0)
    {
        throw std::invalid_argument("thread pool capacity must be positive");
    }

    for (int _ = 0; _ < max_capacity; _++)
    {
        threads.emplace_back(thread_pool::thread_task, this);
    }
};

void thread_pool::run_function(std::function<void(void *)> fn, void *aux)
{

    /* Since we have pushed a new waiting job, we are in charge of
        telling one thread that they can now do work.
    */

    std::lock_guard<std::mutex> guard(waiting_jobs_queue_lock);

    if (shutting_down)
    {
        throw std::logic_error("cannot submit work to a stopped thread pool");
    }

    waiting_jobs.push_back({std::move(fn), aux});
    waiting_jobs_cv.notify_one();
}

thread_pool::~thread_pool()
{
    shut_down();
}

void thread_pool::shut_down()
{
    std::lock_guard<std::mutex> shutdown_guard(shutdown_lock);
    {
        std::lock_guard<std::mutex> queue_guard(waiting_jobs_queue_lock);
        shutting_down = true;
    }

    waiting_jobs_cv.notify_all();

    for (auto &t : threads)
    {
        if (t.joinable())
        {
            t.join();
        }
    }
}

/*
    Runs per thread.
    Implementing drain-based shutdown - i.e. when you shut this thread_pool down,
    every function currently running will run till completion.
*/
void thread_pool::thread_task(thread_pool *tp)
{
    for (;;)
    {
        job curr_job;
        {
            std::unique_lock<std::mutex> lock(tp->waiting_jobs_queue_lock);
            tp->waiting_jobs_cv.wait(lock, [&]
                                     { return !tp->waiting_jobs.empty() || tp->shutting_down; });

            if (tp->waiting_jobs.empty())
            {
                return;
            }

            curr_job = std::move(tp->waiting_jobs.front());
            tp->waiting_jobs.pop_front();
        }

        curr_job.fn(curr_job.aux);
    }
}
