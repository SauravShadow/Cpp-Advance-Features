// Let's see the lambdas functions with standard algorithm
#include <iostream>
#include <vector>
#include <algorithm>
#include <memory>

using namespace std;

int main()
{
    // std::for_each
    
    vector<int> v{1, 2, 3, 4, 5};

    for_each(v.begin(), v.end(), [](int x) {cout << x << " ";});

    // Using captured state in algorithm
    int threshold = 3;

    auto count_large = count_if(v.begin(), v.end(), [threshold](int x){return x > threshold;});
    cout << "\nCount > " << threshold << ": " << count_large << "\n"; 

    // Return type control

    //single return -> When all return statements have the same type
    auto abs_val = [](int x){
        if (x < 0) return -x;
        return x;
    };

    //Explicit return type

    auto divide = [](int a, int b)->double{
        if (b == 0) return 0.0;
        return static_cast<double>(a)/b;
    };

    // Mutable lambdas -> The variable captured inside can be modified

    int x = 10;
    auto plus5 = [x]() mutable{
        x += 5; // Modifies lambdas copies of x
        return x;
    };

    int a = plus5(); // a == 5
    int b = plus5(); // b == 20 (lambda keeps its copy between calls)
    // If you want to modify the original value, just pass it by reference

    auto ptr = std::make_unique<int>(42);
    auto lam = [p = std::move(ptr)]{
        cout << *p << "\n";
    };

    //ptr is now empty (nullptr), ownership moved into lambda
    lam();

}