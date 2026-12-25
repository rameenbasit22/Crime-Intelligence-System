#ifndef REQUEST_WORKER_H
#define REQUEST_WORKER_H
#include "circular_queue.h"
#include <condition_variable>
#include <functional>
#include <mutex>
#include <thread>

class RequestWorker
{
public:
    RequestWorker(int capacity, function<void(Request &)> handler);
    ~RequestWorker();
    RequestWorker(const RequestWorker &other) = delete;
    RequestWorker &operator=(const RequestWorker &other) = delete;

    bool submit(const Request &request);
    void stop();

private:
    CircularQueue queue;
    function<void(Request &)> handler;
    mutex lock;
    condition_variable wake;
    bool running;
    thread worker;

    void run();
};
#endif
