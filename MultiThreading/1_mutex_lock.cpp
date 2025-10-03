// MUTEX
/*
- Mutex = Mutual Exclusion
- It is a lock used to ensure that only one thread can access a shared resource at a time
- Without it -> two threads may read/write the same variable simultaneously -> race condition.
*/


//Example
/*
A single car is available to drive by Shubham and Saurav.
At a time only one can drive the car, once he is done driving then only the other can drive it.
Normally if we run the below thread(without using mutex), we get this output which is wrong
"   Shubham is driving the car.
    Saurav is driving the car.
    Shubham is done driving.

    Saurav is done driving."
*/

#include <iostream>
#include <thread>
#include <mutex>

using namespace std;

mutex carMutex;

void driveCar(string driverName)
{
    unique_lock<mutex> DriveCar(carMutex);
    cout << driverName << " is driving the car.\n";
    this_thread::sleep_for(chrono::seconds(2));
    cout << driverName << " is done driving.\n\n";
    DriveCar.unlock();
}

int main()
{
    thread driver1(driveCar, "Shubham");
    thread driver2(driveCar, "Saurav");

    driver1.join();
    driver2.join();

    return 0;
}

/*
Instead of using unique_lock<> we can use lock_guard<mutex> DriveCar(carMutex)
which once goes out of scope automatically unlock it.
*/