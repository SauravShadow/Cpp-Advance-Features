#include <iostream>

using namespace std;

class Base
{
public:
    Base() 
    {
            cout << "Base Constructor" << endl;
            BaseMember = new int[10];
    }
    virtual ~Base()  //Can you tell why we addded virtual here
    {
        cout << "Base Destructor" << endl;
        delete[] BaseMember;
    }
    virtual void MemberFunc () { cout << "Base Member Func is called" << endl;}
    int* BaseMember;
};

class Derived : public Base
{
public:
    Derived() 
    {
        cout << "Derived Constructor" << endl;
        DerivedMember = new int[15];
    }
    ~Derived() 
    {
        cout << "Derived Destructor" << endl;
        delete[] DerivedMember;
    }
    void MemberFunc () override { cout << "Derived Member Func is called" << endl;}
    int* DerivedMember;
};

#define BASE 0
#define DERIVED 0
#define MIX 1
int main()
{
    #if BASE
    //Base class
    Base BaseInstance;
    BaseInstance.MemberFunc();

    #endif 

    #if DERIVED
    //Derived class
    Derived DerivedInstance;
    DerivedInstance.MemberFunc();

    #endif

    #if MIX
    //Interesting one
    Base* instance = new Derived();
    instance->MemberFunc();
    instance->Base::MemberFunc();
    delete instance;
    #endif
}