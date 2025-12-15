//Virtual Tables
/*
vtables are a mechanism C++ uses to support polymorphism and dynamic dispatch. They enable the correct function to
be called at runtime based on the object's type, not the pointer type.

Working: 
- When we declare a virtual function in a base class, the compiler creates a vtable for that class.
- Each class with virtual functions gets its own vtable containing pointers to its virtual functions.
- Each object of a class with virtual functions contains a hidden pointer to its class's vtable.
- When we call a virtual function, the compiler used the vptr to look up the correct functions in the vtable and calls it.

*/

#include <iostream>
using namespace std;

class Base 
{
public:
    virtual void func1() { cout << "Base::func1" << endl; }
    virtual void func2() { cout << "Base::func2" << endl; }
    void func3() { cout << "Base::func3" << endl; }  // Not virtual
};
    
class Derived : public Base 
{
public:
    void func1() override { cout << "Derived::func1" << endl; }
    void func2() override { cout << "Derived::func2" << endl; }
};
    
int main()
{
    // Usage
    Base* ptr = new Derived();
    ptr->func1();  // Calls Derived::func1 (uses vtable)
    ptr->func2();  // Calls Derived::func2 (uses vtable)
    ptr->func3();  // Calls Base::func3 (no vtable, compile-time binding)
    return 0;
}

//Virtual Pointer
/*
It is a hidden member pointer added by the compiler to objects of classes with virtual functions.
It points to the class's vtable. It is implicitly added to the class. Each object has its own vptr, which points for its
actual vtype.

Flow 
ptr->func1();
1. Compiler sees virtual function call
2. Reads vptr from the derived object (points to the derived vtable)
3. Looks up func1 in derived vtable
4. Calls Derived::func1 (not Base::func1)

The vptr enables runtime polymorphism: even though ptr is a Bse*, the vptr is the actual derived object ensures the correct
function is called.
*/
