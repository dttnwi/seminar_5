#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore>

using namespace std;

class ParkingLot
{
    int cap;
    int zan;
    counting_semaphore<> sem;
    mutex m;

public:
    ParkingLot(int c) : cap(c), zan(0), sem(c) {}

    void park(bool vip, int timeout)
    {
        if (!sem.try_acquire_for(chrono::milliseconds(timeout)))
        {
            cout << this_thread::get_id() << " timeout" << endl;
            return;
        }

        {
            lock_guard<mutex> lock(m);
            zan++;
        }

        cout << this_thread::get_id()
            << (vip ? " VIP" : " NORMAL")
            << " park " << zan << "/" << cap << endl;

        this_thread::yield();
    }

    void leave()
    {
        {
            lock_guard<mutex> lock(m);
            zan--;
        }

        sem.release();

        cout << this_thread::get_id() << " leave" << endl;
    }
};