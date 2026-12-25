#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H
#include "request.h"

class CircularQueue
{
public:
    CircularQueue(int capacity);
    ~CircularQueue();
    CircularQueue(const CircularQueue &other) = delete;
    CircularQueue &operator=(const CircularQueue &other) = delete;

    bool enqueue(const Request &request);
    bool dequeue(Request &request);
    bool is_empty() const;
    bool is_full() const;
    int size() const;
    int capacity() const;

private:
    Request *items;
    int cap;
    int head;
    int tail;
    int count;
};
#endif
