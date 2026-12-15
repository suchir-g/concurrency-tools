#include <iostream>
#include <vector>
#include <string>
#include "../thread-pool.hpp"

void assert(bool b)
{
    if (!b)
    {
        std::cout << "assertion failed" << std::endl;
        abort();
    }
}

/* Default initialised to 0*/
int global_counter;

/*
    This fn is in the form of a thread_task - a void(void*) fn and a void* aux
*/
void increment_ctr(void *ctr_ptr)
{
    int *int_ptr = (int *)ctr_ptr;
    (*int_ptr) = (*int_ptr) + 1;
}

int main()
{

    assert(global_counter == 0);
    std::cout << "got here! " << std::endl;

    {
        thread_pool pool(3);

        pool.run_function(increment_ctr, &global_counter);
        pool.run_function(increment_ctr, &global_counter);
        pool.run_function(increment_ctr, &global_counter);
        pool.run_function(increment_ctr, &global_counter);
    }

    std::cout << global_counter << std::endl;
    assert(global_counter == 4);

    return 0;
}