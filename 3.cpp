#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <semaphore>

using namespace std;

template<typename T>
class SemaphoreBuffer
{
    vector<vector<T>> buf;
    vector<counting_semaphore<>> empty;
    vector<counting_semaphore<>> full;
    vector<mutex> m;

public:
    SemaphoreBuffer(int k, int size)
    {
        buf.resize(k);
        empty.resize(k, counting_semaphore<>(size));
        full.resize(k, counting_semaphore<>(0));
        m.resize(k);
    }

    void produce(T v, int i, int timeout)
    {
        if (!empty[i].try_acquire_for(chrono::milliseconds(timeout)))
        {
            cout << this_thread::get_id() << " timeout prod" << endl;
            return;
        }

        {
            lock_guard<mutex> lock(m[i]);
            buf[i].push_back(v);
        }

        full[i].release();

        cout << this_thread::get_id()
            << " produce " << i << endl;
    }

    T consume(int i, int timeout)
    {
        if (!full[i].try_acquire_for(chrono::milliseconds(timeout)))
        {
            cout << this_thread::get_id() << " timeout cons" << endl;
            return T();
        }

        T v;

        {
            lock_guard<mutex> lock(m[i]);
            v = buf[i].back();
            buf[i].pop_back();
        }

        empty[i].release();

        cout << this_thread::get_id()
            << " consume " << i << endl;

        return v;
    }
};