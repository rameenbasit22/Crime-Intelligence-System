#include "request_worker.h"
#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int failed = 0;
    vector<int> processed;
    vector<thread::id> threads_used;

    {
        RequestWorker worker(16, [&](Request &r) {
            processed.push_back(r.id);
            threads_used.push_back(this_thread::get_id());
        });

        vector<thread> producers;
        for (int p = 0; p < 4; p++)
        {
            producers.push_back(thread([&worker, p]() {
                for (int i = 0; i < 250; i++)
                {
                    Request r;
                    r.id = p * 1000 + i;
                    r.user_id = p;
                    r.action = "add_case";
                    r.body = "";
                    while (!worker.submit(r))
                    {
                        this_thread::yield();
                    }
                }
            }));
        }
        for (size_t i = 0; i < producers.size(); i++)
        {
            producers[i].join();
        }
        worker.stop();

        if (worker.submit(Request()))
        {
            cout << "submit after stop failed" << endl;
            failed++;
        }
    }

    if (processed.size() != 1000)
    {
        cout << "not all requests processed failed" << endl;
        failed++;
    }

    int last[4] = {-1, -1, -1, -1};
    for (size_t i = 0; i < processed.size(); i++)
    {
        int p = processed[i] / 1000;
        int n = processed[i] % 1000;
        if (n != last[p] + 1)
        {
            cout << "order per user failed" << endl;
            failed++;
            break;
        }
        last[p] = n;
    }

    for (size_t i = 1; i < threads_used.size(); i++)
    {
        if (threads_used[i] != threads_used[0])
        {
            cout << "more than one worker thread failed" << endl;
            failed++;
            break;
        }
    }

    if (failed == 0)
    {
        cout << "all request worker tests passed" << endl;
    }
    return failed;
}
