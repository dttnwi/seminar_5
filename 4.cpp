#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <semaphore>

using namespace std;

class PrinterQueue
{
    struct Z
    {
        string doc;
        int pr;
    };

    vector<Z> q;
    counting_semaphore<> sem;
    mutex m;

public:
    PrinterQueue(int n) : sem(n) {}

    void printJob(string doc, int pr, int timeout)
    {
        if (!sem.try_acquire_for(chrono::milliseconds(timeout)))
        {
            cout << this_thread::get_id()
                << " pr job return" << endl;
            return;
        }

        int i = 0;

        {
            lock_guard<mutex> lock(m);

            q.push_back({ doc, pr });
            i = q.size() - 1;
        }

        cout << this_thread::get_id()
            << " print " << pr << endl;

        this_thread::yield();

        sem.release();
    }
};