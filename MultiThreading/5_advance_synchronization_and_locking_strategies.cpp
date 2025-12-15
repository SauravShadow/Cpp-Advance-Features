/*
In this we will learn more efficient and flexible locking techniques.
    - std::unique_lock - more control than lock_guard
    - std::shared_mutex - read-write locks to allow multiple readers but one writer
    - std::scoped_lock - lock multiple mutexes safely (avoiding deadlock)
    - std::timed_mutex - implement timeout-based locks
    - Deadlock avoidance techniques - lock ordering, try_lock pattern, resource heirarchy.

Most real systems rely on read-write patterns and multiple resources -> These locks help scalability and safety.
*/

///////////        try_lock            /////////////
/*
When multiple thread wants to access the shared data, we use mutexes to ensure only one thread can modify or read it at a time

Normally we use:
mtx.lock();
//critical section
mtx.unlock();

But in the above lock blocks the thread until the mutex is available

try_lock
- It tries to acquire the lock immediately
- If the lock is already held by another thread, it does not block - it just return false.
- If it suceeds, it returns true.
*/

//Basic Example try_lock with mutex
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <vector>
#include <shared_mutex>

std::mutex mtx;

void worker(int id)
{
    for (int i = 0; i < 5; i++)
    {
        if (mtx.try_lock()) // non blocking attempt. if mtx is free it will lock it and go inside do the operation and unlock it
        {
            std::cout << "Thread " << id << " acquired the lock\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            mtx.unlock();
        }
        else
        {
            std::cout << "Thread " << id << "could NOT acquire the lock, doing something else\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    }
}

////////////////////   try_lock with multiple mutexes ///////////////////////
/*
Tries to lock all the mutexes without dead lock.
if one fails, it unlocks the others and return the index of the failed mutex.
*/

using namespace std;

int X = 0, Y = 0;
std::mutex m1, m2;

void waitForSomeTime(int sec)
{
    this_thread::sleep_for(chrono::seconds(sec));
}

void incrementXY(int& XorY, std::mutex& m, const char* desc)
{
    for (int i = 0; i < 5; i++)
    {
        m.lock();
        ++XorY;
        cout << desc << XorY << '\n';
        m.unlock();
        waitForSomeTime(1);
    }
}

void consumeXY()
{
    int useCount = 5;
    int XplusY = 0;
    while(1)
    {
        int lockResult = std::try_lock(m1, m2); 
        //In the above it tries to lock all the thread (m1 and m2) if success return -1 and if not unlocks all and
        //returns the 0-based index of the lock which failed.
        if(lockResult == -1)
        {
            if(X != 0 && Y != 0)
            {
                --useCount;
                XplusY += X + Y;
                X = 0;
                Y = 0;
                cout << "XPlusY " << XplusY << '\n';
            }
            m1.unlock();
            m2.unlock();
            if (useCount == 0) break;
        }
        else
        {
            this_thread::sleep_for(chrono::milliseconds(10));
        }
    }
}


///////////////////// shared_mutex //////////////////////////
/*
A share_mutex allows two kinds of locks:
    Read Lock - Multiple threads can hold the shared lock simultaneously, allowing for only reading of shared data.
    Write Lock - Only one thread can hold this lock.

This allows a reader writer pattern, improving performance when reads are frequent and writes are rare.
*/

shared_mutex rw_mutex; // shared mutex
int counter = 0;

void reader(int id)
{
    for (int i = 0; i < 5; ++i)
    {
        std::shared_lock<std::shared_mutex> lock(rw_mutex); // acquire read lock
        std::cout <<"[Reader " << id << "] reads counter = " << counter << "\n";
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

void writer(int id)
{
    for (int i = 0; i < 5; ++i)
    {
        std::unique_lock<std::shared_mutex> lock(rw_mutex); // acquire write lock
        ++counter;
        std::cout << ">>> [Writer " << id << "] increments counter to " << counter << "\n";
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

int main()
{
    ///////////############### try_lock with multiple mutexes
    std::thread t1(incrementXY, std::ref(X), std::ref(m1), "X");
    std::thread t2(incrementXY, std::ref(Y), std::ref(m2), "Y");
    std::thread t3(consumeXY);

    t1.join();
    t2.join();
    t3.join();

    ///////////############### shared_mutex for better reading
    std::vector<std::thread> threads;

    // 3 readers
    for(int i = 1; i <= 3; ++i)
    {
        threads.emplace_back(reader, i);
    }

    threads.emplace_back(writer, 1);

    for (auto& t: threads)
    {
        t.join();
    }
    
    std::cout << "Final counter = " << counter << "\n";


    return 0;
}

