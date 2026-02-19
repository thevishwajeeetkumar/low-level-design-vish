// Singleton Pattern is a creational design pattern that guarantees a class has only one instance(object) and
// provides a global point of access to it.
#include <bits/stdc++.h>
using namespace std;

Implementation : --

                 1. Lazy Initialization : -In this approach,
                                          the singleton instance is created only when it is first requested.This can be implemented using a static pointer to the instance and a method to access it.

                                          class LazySingleton
{
private:
    static LazySingleton *instance;
    LazySingleton() {}

public:
    statc LazySingleton *getInstance()
    {
        if (instance == nullptr)
        {
            instance = new LazySingleton();
        }
        return instance;
    }
}

    2. Thread -
    Safe Singleton
        In a multithreaded environment,
    the lazy initialization approach can lead to multiple instances being created if two threads access the getInstance() method simultaneously.To make it thread - safe, we can use a mutex to synchronize access to the instance creation.

                                                                                                                                                                          class ThreadSafeSingleTon
{
private:
    static ThreadSafeSingleTon *instance;
    static mutex lock;
    ThreadSafeSingleTon() {}

public:
    static ThreadSafeSingleTon *getInstance()
    {
        lock_guard<mutex> guard(lock);
        if (instance == nullptr)
        {
            instance = new ThreadSafeSingleTon();
        }
        return instance;
    }
}

    3. Double -
    Checked Locking Singleton
        This approach reduces the overhead of acquiring a lock by first checking if the instance is already created before acquiring the lock.This can improve performance in scenarios where the singleton instance is accessed frequently.

    class DoubleCheckedLockingSingleton
{
private:
    static DoubleCheckedLockingSingleton *instance;
    static mutex lock;
    DoubleCheckedLockingSingleton() {}

public:
    static DoubleCheckedLockingSingleton *getInstance()
    {
        if (instance == nullptr)
        {
            lock_guard<mutex> guard(lock);
            if (instance == nullptr)
            {
                instance = new DoubleCheckedLockingSingleton();
            }
        }
        return instance;
    }
}

4. Eager Initialization
    In this approach,
    the singleton instance is created at the time of class loading.This is a simple and thread - safe way to implement a singleton, but it may lead to resource wastage if the instance is never used.

                                                                                                                                    class EagerSingleton
{
private:
    static EagerSingleton *instance;
    EagerSingleton() {}

public:
    static EagerSingleton *getInstance()
    {
        return instance;
    }
}

// can waste resouces but it is thread safe and suitable if app always creates and uses singleton instance

5. Bill Pugh Singleton
    This approach uses a static inner helper class to hold the singleton instance.The instance is created when the inner class is loaded,
    which ensures thread safety and lazy initialization.

    class BillPughSingleton
{
private:
    BillPughSingleton() {}

public:
    static BillPughSingleton *getInstance()
    {
        static BillPughSingleton instance;
        return &instance;
    }
    }


6. Static Block Initialization
    In this approach, the singleton instance is created in a static block. This allows for exception handling during instance creation, which is not possible with eager initialization.

    class StaticBlockSingleton
    {
    private:
        static StaticBlockSingleton *instance;

        StaticBlockSingleton()
        {
            // Simulate possible exception
            // throw runtime_error("Failed to initialize");
        }

    public:
        static StaticBlockSingleton *getInstance()
        {
            return instance;
        }

        static void init()
        {
            try
            {
                instance = new StaticBlockSingleton();
            }
            catch (...)
            {
                throw runtime_error("Exception occurred in creating singleton instance");
            }
        }
    }

    7. Enum Singleton
        In C++,
        we can use an enum to implement a singleton.This approach is thread - safe and provides a simple way to ensure that only one instance of the class exists.

                                                                              class EnumSingleton
    {
    private:
        EnumSingleton() {}

    public:
        static EnumSingleton *getInstance()
        {
            static EnumSingleton instance;
            return &instance;
        }

        void doSomething()
        {
            cout << "Doing something..." << endl;
        }
    }

    // Usage
    // 1.Logger Classes
    // 2.Database Connection Pool
    // 3.Configuration Settings
    // 4.Thread Pool
    // 5.Cache Management
    // 6.File System Access
    // 7.Application State Management
    // 8.Resource Management
    // 9. Global Counters or Unique ID Generators

    // Classes using the singleton can become tightly coupled to the singleton class. This can make it difficult to test specially unit test and maintain the code, as changes to the singleton class may affect all classes that depend on it.