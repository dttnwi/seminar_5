#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <semaphore>
#include <atomic>

using namespace std;

class Task
{
public:
    int id;
    int slots;
    int time;
    int pr;

    Task(int i, int s, int t, int p)
        : id(i), slots(s), time(t), pr(p) {
    }
};

struct cmp
{
    bool operator()(Task a, Task b)
    {
        return a.pr < b.pr;
    }
};

class TaskScheduler
{
    priority_queue<Task, vector<Task>, cmp> q;
    counting_semaphore<> sem;
    mutex m;
    atomic<int> done;

public:
    TaskScheduler(int res) : sem(res)
    {
        done = 0;
    }

    void submit(Task t)
    {
        lock_guard<mutex> lock(m);
        q.push(t);
    }

    void worker()
    {
        while (true)
        {
            Task t(0, 0, 0, 0);

            {
                lock_guard<mutex> lock(m);

                if (q.empty())
                    continue;

                t = q.top();
                q.pop();
            }

            sem.acquire(t.slots);

            cout << this_thread::get_id()
                << " task " << t.id
                << " slots " << t.slots << endl;

            this_thread::sleep_for(chrono::milliseconds(t.time));

            sem.release(t.slots);

            done++;
        }
    }
};