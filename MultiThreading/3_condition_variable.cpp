/*
A condition variable in multi-threading is a synchronization mechanism that allows threads to wait(block)
until a certain condition becomes true - typically when other thread signals that something has changed.

// Conceptually
- Thread A locks a mutex and check a shared condition.
- If the condition isn't met -> it waits on the condition variable
- Thread B modifies the shared data and then calls notify_one() or notify_all() on the condition variable.
- THread A wakes up, re-acquires the mutex, recheck the condition and proceeds. 
*/

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
bool ready = false;

void worker()
{
    std::unique_lock<std::mutex> wLock(mtx);
    std::cout << "Worker waiting ...\n";

    cv.wait(wLock, [] {return ready;});

    //Here int the above wait it automatically release the mutex until ready is true
    // If woken up, recheck ready. If still flase go back to waiting.

    std::cout << "Worker proceeding!\n";
}

void notifier()
{
    std::this_thread::sleep_for(std::chrono::seconds(2));
    {
        std::lock_guard<std::mutex> lock(mtx);
        ready = true;
        std::cout << "Notifier set ready = true\n";
    }
    cv.notify_one();
};

int main()
{
    std::thread t1(worker);
    std::thread t2(notifier);

    t1.join();
    t2.join();
}