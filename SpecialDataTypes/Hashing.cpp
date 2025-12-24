//Hashing
/*
Technique to map data to fixed size values(hash values) so that lookup, insertion, and deletion are very fast.

//CORE Idea
- Take a key(int, string, object, etc.)
- Apply a hash function
- Convert it into a index in an array(bucket)
- Store or retrieve the value from that bucket 
*/

#include <iostream>

using namespace std;

int main()
{
    hash<int> h;
    cout << h(421212) << endl;

    hash<string> hS;
    cout << hS("Subaru") << endl;
}