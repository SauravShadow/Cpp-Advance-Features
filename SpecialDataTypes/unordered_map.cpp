//High-level design of unordered_map
/*
- Array of buckets
- Each bucket = linked list of (key, value)

To handle collision (seperate chaining), we use linked list.
*/

#include <vector>

using namespace std;

//CORE DATA STRUCTURE
template<typename K, typename V>
struct Node
{
    K key;
    V value;
    Node* next;

    Node(const K& k, const V& v): key(k), value(v), next(nullptr) {}
};

//HASH TABLE CLASS SKELETON
template<typename K, typename V>
class MyUnorderedMap
{
private:
    vector<Node<K, V>*> buckets;
    size_t bucketCount;
    size_t currentSize;
    float maxLoadFactor = 0.75;

    size_t getIndex(const K& key) const
    {
        return hash<K>{}(key)% bucketCount;
    }

    void rehash();

public:
    MyUnorderedMap(size_t initialBuckets = 8);
    ~MyUnorderedMap();

    void insert(const K& key, const V& value);
    void find(const K& key, V& out) const;
    bool erase(const K& key);
    size_t size() const { return currentSize;}
};

// CONSTRUCTOR AND DESTRUCTOR

template<typename K, typename V>
MyUnorderedMap<K, V>::MyUnorderedMap(size_t initialBuckets)
    : bucketCount(initialBuckets), currentSize(0)
    {
        buckets.resize(bucketCount, nullptr);
    }

template<typename K, typename V>
MyUnorderedMap<K, V>::~MyUnorderedMap()
{
    for (auto head: buckets)
    {
        while(head)
        {
            Node<K, V>* temp = head;
            head = head->next;
            delete temp;
        }
    }
}

//INSERT Operation (O(1) avg)
/*
1. Hash Key
2. Go to bucket
3. Update if key exists
4. Else push at head
5. Check load factor
*/

//Rehasing 
/*
When load factor grows too large, we:
- Double bucket count
- Reinsert all elements
*/

// unordered_map uses a hash table with seperate chaining, where keys are hashed into buckets, collisions are handled by linked
// and rehasing occurs when the load factors exceeds a threshold.

