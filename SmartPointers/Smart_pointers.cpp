// Smart Pointers
/*
Smart pointers are RAII (Resource Acquisition is Initialization) wrapper around raw pointers that 
manage memory automatically. They deallocate memory when the object goes out of scope, reducing
leaks and double-deletion.
It takes care of the following problems:
- Memory leaks
- Double deletion
- Dangling Pointers
- Exception safety
*/

#include <iostream>
#include <memory>

#define UNIQUE 0
#define SHARED 1
using namespace std;
// unique_ptr -> Exclusive ownership
/*
- Single owner -> cannot be copied, only moved
- Automatically deletes when it goes out of scope
- Zero overhead
*/
#if UNIQUE
int main()
{
    unique_ptr<int> p = make_unique<int>(10);
    //unique_ptr<int> p2 = p;  Compile Error

    unique_ptr<int> p3 = std::move(p);
    cout << *p3;
}
#endif
// shared_ptr 
/*
Multiple pointers can own the same object.
*/
#if SHARED
int main()
{
    shared_ptr<int> p1 = make_shared<int>(10);
    shared_ptr<int> p2 = p1;

    cout << p1.use_count();

    weak_ptr<int> wp;

    {
        auto sp = make_shared<int>(42);
        wp = sp;
    }

    if (auto s = wp.lock()) // Safely checks if object exists
    {
        cout << *s;
    } 
    else 
    {
        cout << "expired";
    }

}
/*
shared_ptr has:
- pointer to object
- pointer to control block

Control block contains:
- strong reference count
- weak reference count
- deleter
*/
#endif