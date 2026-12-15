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

    waiting_jobs.push_back({fn, aux});
    waiting_jobs_cv.notify_one();
}

thread_pool::~thread_pool()
{

    shutting_down = true;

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
        std::unique_lock<std::mutex> ul(tp->waiting_jobs_queue_lock);
        tp->waiting_jobs_cv.wait(ul, [&]
                                 { return tp->waiting_jobs.size() != 0; });

        /*

            something can be prempted here, and waiting_jobs can become empty.
            need to check if this is prevented by the unique lock, since we are in it's scope?

        */

        curr_job = tp->waiting_jobs.front();
        tp->waiting_jobs.pop_front();

        curr_job.fn(curr_job.aux);
    }
}
