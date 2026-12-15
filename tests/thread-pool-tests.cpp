#include <atomic>
#include <iostream>
#include "../thread-pool.hpp"

void assert(bool b)
{
    if (!b)
    {
        std::cout << "assertion failed" << std::endl;
        abort();
    }
}

/*
    This fn is in the form of a thread_task - a void(void*) fn and a void* aux
*/
void increment_ctr(void *ctr_ptr)
{
    auto *counter = static_cast<std::atomic<int> *>(ctr_ptr);
    counter->fetch_add(1);
}

int main()
{

    std::atomic<int> completed{0};

    {
        thread_pool pool(3);

        for (int i = 0; i < 10; ++i)
        {
            pool.run_function(increment_ctr, &completed);
        }
    }

    assert(completed.load() == 10);

    return 0;
}