/*
An atomic operation is one that completes in one unbreakable step, so no other thread can see an intermediate state.
It is crucial for writing thread-safe code without unexpected race condition.
*/

//Example
/*
int counter = 0;
void increment()
{
    counter++; // Not atomic
}

counter++ looks like a simple step, but it actually involves:
    - Read the value of counter
    - Add 1
    - Write the new value back'

if two threads runs at the same time 
    Thread A reads 0;
    Thread B reads 0;
    Thread A writes 1;
    Thread B writes 1 -> Race Condition
*/

#include <iostream>
#include <thread>
#include <vector>
#include <atomic>

std::atomic<int> counter1(0);
int counter2 = 0;

void increment(int times)
{
    for (int i = 0; i < times; i++)
    {
        counter1++;
        counter2++;
    }
};

int main()
{
    int num_threads = 4;
    int increment_per_thread = 1000000;

    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; i++)
    {
        threads.emplace_back(increment, increment_per_thread);
    }

    for (auto& t: threads)
    {
        t.join();
    }

    std::cout << "Expected counter with/without atomic = " << num_threads*increment_per_thread << std::endl;
    std::cout << "Actual counter with atomic = " << counter1 << std::endl;
    std::cout << "Actual counter without atomic = " << counter2 << std::endl;

}


/*
Both mutex and atomic are used to prevent race conditions, but they work in different ways.

Atomic:
    - Protects a single operation thread safe.
    - Hardware level CPU instruction.
    - Low(fast).
Mutex:
    - Protects a block of code or multiple opearations.
    - OS-level-lock - thread must acquire and release.
    - Higher (locking + context switching)
*/
