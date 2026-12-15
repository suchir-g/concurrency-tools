#include <thread-pool.hpp>

/* Naive implementation:
    threads spin, until waiting jobs is non empty.
    they take that job, execute it and then return
*/

thread_pool::thread_pool(int _max_capacity)
    : max_capacity(_max_capacity)
{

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

    waiting_jobs.push_back({fn, aux});
    waiting_jobs_cv.notify_one();
}

thread_pool::~thread_pool()
{

    shutting_down = true;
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
    job curr_job;

    while (!tp->shutting_down)
    {
        bool acquired_curr_job{};
        // We only need the lock, when trying to grab an item from the queue
        {
            std::unique_lock<std::mutex> ul(tp->waiting_jobs_queue_lock);
            tp->waiting_jobs_cv.wait(ul, [&]
                                     { return (tp->waiting_jobs.size() > 0) || tp->shutting_down; });

            if (tp->waiting_jobs.size() > 0)
            {
                acquired_curr_job = true;
                curr_job = tp->waiting_jobs.front();
                tp->waiting_jobs.pop_front();
            }
        }

        if (acquired_curr_job)
        {
            curr_job.fn(curr_job.aux);
        }
    }
}
