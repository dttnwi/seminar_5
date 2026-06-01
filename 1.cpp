#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <semaphore>
#include <atomic>
#include <condition_variable>

using namespace std;

template<typename T>
class ResourcePool
{
    vector<T> resursi;
    counting_semaphore<> sem;
    mutex m;
    atomic<int> fail;

public:
    ResourcePool(int n, vector<T> r)
        : sem(n), resursi(r)
    {
        fail = 0;
    }

    T acquire(int priority, int timeout_ms)
    {
        if (!sem.try_acquire_for(chrono::milliseconds(timeout_ms)))
        {
            fail++;
            throw runtime_error("timeout");
        }

        unique_lock<mutex> lock(m);

        T r = resursi.back();
        resursi.pop_back();

        cout << this_thread::get_id()
            << " pr " << priority
            << " acquire" << endl;

        return r;
    }

    void release(T r)
    {
        {
            lock_guard<mutex> lock(m);
            resursi.push_back(r);
        }

        sem.release();

        cout << this_thread::get_id()
            << " release" << endl;
    }
};