#include "request_worker.h"
using namespace std;

RequestWorker::RequestWorker(int capacity, function<void(Request &)> handler) : queue(capacity)
{
    this->handler = handler;
    running = true;
    worker = thread(&RequestWorker::run, this);
}

RequestWorker::~RequestWorker()
{
    stop();
}

bool RequestWorker::submit(const Request &request)
{
    bool added = false;
    {
        unique_lock<mutex> guard(lock);
        if (running)
        {
            added = queue.enqueue(request);
        }
    }
    if (added)
    {
        wake.notify_one();
    }
    return added;
}

void RequestWorker::stop()
{
    {
        unique_lock<mutex> guard(lock);
        running = false;
    }
    wake.notify_all();
    if (worker.joinable())
    {
        worker.join();
    }
}

void RequestWorker::run()
{
    while (true)
    {
        Request request;
        {
            unique_lock<mutex> guard(lock);
            while (queue.is_empty() && running)
            {
                wake.wait(guard);
            }
            if (queue.is_empty())
            {
                return;
            }
            queue.dequeue(request);
        }
        handler(request);
    }
}
