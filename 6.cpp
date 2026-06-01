#include <iostream>
#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <semaphore>
#include <atomic>

using namespace std;

class FileChunk
{
public:
    int cid;
    int fid;
    size_t size;

    void download()
    {
        this_thread::sleep_for(chrono::milliseconds(10));
    }
};

class FileDownload
{
public:
    int fid;
    atomic<int> done;
    int total;

    FileDownload(int i, int t)
    {
        fid = i;
        total = t;
        done = 0;
    }

    bool is_complete()
    {
        return done == total;
    }

    void mark()
    {
        done++;
    }
};

class DownloadManager
{
    queue<FileChunk> q;
    counting_semaphore<> files;
    counting_semaphore<> chunks;
    mutex m;
    atomic<int> doneFiles;

public:
    DownloadManager(int f, int c)
        : files(f), chunks(c)
    {
        doneFiles = 0;
    }

    void add_file(FileDownload f)
    {
        for (int i = 0; i < f.total; i++)
        {
            q.push({ i, f.fid, 100 });
        }
    }

    void download_worker()
    {
        while (true)
        {
            FileChunk c;

            {
                lock_guard<mutex> lock(m);

                if (q.empty())
                    continue;

                c = q.front();
                q.pop();
            }

            chunks.acquire();

            cout << this_thread::get_id()
                << " file " << c.fid
                << " chunk " << c.cid << endl;

            c.download();

            chunks.release();
        }
    }
};