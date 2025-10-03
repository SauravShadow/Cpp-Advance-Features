/*
Let take a basic bank account simulation where multiple threads deposits and withdraw money
*/

#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

class BankAccount
{
    long long balance;
    mutex mLock;

public:
    BankAccount(long long intialBalance) : balance(intialBalance){}

    void deposit(long long amount, string name)
    {
        lock_guard<mutex> lock(mLock);
        
        cout << name << " is depositing " << amount << "...\n";
        this_thread::sleep_for(chrono::seconds(1));
        balance += amount;
        cout << name << " finished deposit. Balance: " << balance << "\n";
    }

    void withdraw(long long amount, string name)
    {
        lock_guard<mutex> lock(mLock);
        
        cout << name << " is withdrawing " << amount << "...\n";
        this_thread::sleep_for(chrono::seconds(1));
        if (balance >= amount)
        {
            balance -= amount;
            cout << name << " finished withdrawing. Balance: " << balance << "\n";
        }
        else 
        {
            cout << name << " does not have enough balance to withdraw.\n";
        }

    }

    long long getBalance()
    {
        lock_guard<mutex> lock(mLock);
        return balance;
    }
};

// Thread function simulating random transaction
void accountActivity(BankAccount &acc, const string &name)
{
    for (int i = 0; i < 3; i++)
    {
        acc.deposit(100, name);
        acc.withdraw(50, name);
    }
};

int main()
{
    BankAccount account(200);

    thread t1(accountActivity, ref(account), "Saurav");
    thread t2(accountActivity,ref(account), "Shubham");
    thread t3(accountActivity,ref(account), "Adithya");

    t1.join();
    t2.join();
    t3.join();

    cout << "\nFinal Balance: " << account.getBalance() << "\n";

    return 0;
}

// In the above sometimes you will see that after Saurav, Adithya has started operation 
// instead of Shubham, for this we will see next the condition variable and atomic to order the threads