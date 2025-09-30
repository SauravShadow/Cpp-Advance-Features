//MULTI-THREADING
/*
A program is divided into multiple smaller units of execution called threads, which can run concurrently.
Each thread shares the same memory space of the space but executes independently.
*/

#include <iostream>
#include<thread>
#include <chrono>

void task1 () 
{
    for (int i = 0; i < 5; i++)
    {
        std::cout << "Task1 running\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // Pause a bit
    }
}

void taskn (int n)
{
    for (int i = 2; i < n; i++)
    {
        std::cout << "Task" << i << " running\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // Pause a bit
    }
}

int main ()
{
    std::thread t1(task1);
    std::thread t2(taskn, 8); // Here for task 2 input is also given

    t1.join(); //Wait for t1 to end
    t2.join(); //Wait for t2 to end

    //t1.detach();
    //t2.detach();

    std::cout << "Both task finished!\n";

    //std::this_thread::sleep_for(std::chrono::seconds(1)); // Pause a bit

    return 0;
}

// Here main is also a thread, if we don't call join, main does not wait for t1 and t2 to finish reaching the end of program 
// killing both the threads abruptly

// In the above case we can use t1.detach(), t2.detach() -> Making the threads run independently in the background
// Still we need to make the thread alive so wait for some time for the thread to finish before exiting main.