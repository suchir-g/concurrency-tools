#include <atomic>
#include <iostream>
#include <concurrency_tools/thread_pool.hpp>

void assert(bool b)
{
    if (!b)
    {
        std::cout << "assertion failed" << std::endl;
        abort();
    }
}

void increment_ctr(std::atomic<int> *counter, int amount)
{
    counter->fetch_add(amount);
}

int main()
{

    std::atomic<int> completed{0};

    {
        thread_pool pool(3);

        for (int i = 0; i < 10; ++i)
        {
            pool.run_function(increment_ctr, &completed, 1);
        }
    }

    assert(completed.load() == 10);

    return 0;
}