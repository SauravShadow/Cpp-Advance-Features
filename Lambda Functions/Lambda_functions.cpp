// Lambda Functions
/*
It is an anonymous functions object that one can define inline usually at the place where it is needed.

Basic syntax:
[capture-list] (parameter-list) mutable noexcept(specifier) -> return_type {func body}

Most pieces are optional. The minimal lambda is: [] {} // does nothing, take nothing, returns void
*/

#include <iostream>

using namespace std;

int main()
{

    // Without parameter
    auto twice = [] (int x) {return x*2;};
    int y = twice(21);

    auto hello = [] {cout << "Hello, this is Subaru!. How you doing?"<< endl;};

    auto print = [] (auto x) {cout << x << endl;};

    hello();
    print(y);

    // With parameter and return

    auto add = [] (int a, int b) {return a + b;};
    print(add(2,3));

    // Let's try capturing the outside variable
    int m = 20;
    int n = 21;

    auto adds = [m, n] {return m + n;};
    print(adds());
    // Here the lambda stores the copy of x and y at the time of creation

    // Same but capturing by reference
    auto add_ref = [&m, &n] {return m + n;};

    m = 40;
    n = 41;
    print(add_ref());

    // Default captures
    /*
    -> Capture everything by value: [=]
    -> Capture everything by reference: [&]
    */



}