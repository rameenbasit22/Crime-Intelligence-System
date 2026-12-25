#include "circular_queue.h"

CircularQueue::CircularQueue(int capacity)
{
    if (capacity < 1)
    {
        capacity = 1;
    }
    cap = capacity;
    items = new Request[cap];
    head = 0;
    tail = 0;
    count = 0;
}

CircularQueue::~CircularQueue()
{
    delete[] items;
}

bool CircularQueue::enqueue(const Request &request)
{
    if (is_full())
    {
        return false;
    }
    items[tail] = request;
    tail = (tail + 1) % cap;
    count++;
    return true;
}

bool CircularQueue::dequeue(Request &request)
{
    if (is_empty())
    {
        return false;
    }
    request = items[head];
    head = (head + 1) % cap;
    count--;
    return true;
}

bool CircularQueue::is_empty() const
{
    return count == 0;
}

bool CircularQueue::is_full() const
{
    return count == cap;
}

int CircularQueue::size() const
{
    return count;
}

int CircularQueue::capacity() const
{
    return cap;
}
