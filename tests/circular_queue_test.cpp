#include "circular_queue.h"
#include <iostream>
using namespace std;

static Request make_request(int id)
{
    Request r;
    r.id = id;
    r.user_id = 1;
    r.action = "add_case";
    r.body = "";
    return r;
}

int main()
{
    int failed = 0;
    CircularQueue queue(3);
    Request r;

    if (!queue.is_empty() || queue.dequeue(r))
    {
        cout << "empty queue failed" << endl;
        failed++;
    }

    queue.enqueue(make_request(1));
    queue.enqueue(make_request(2));
    queue.enqueue(make_request(3));

    if (!queue.is_full() || queue.enqueue(make_request(4)) || queue.size() != 3)
    {
        cout << "full queue failed" << endl;
        failed++;
    }

    if (!queue.dequeue(r) || r.id != 1 || !queue.dequeue(r) || r.id != 2)
    {
        cout << "first in first out failed" << endl;
        failed++;
    }

    queue.enqueue(make_request(4));
    queue.enqueue(make_request(5));
    if (!queue.is_full() || queue.size() != 3)
    {
        cout << "wrap around size failed" << endl;
        failed++;
    }

    int expected[3] = {3, 4, 5};
    for (int i = 0; i < 3; i++)
    {
        if (!queue.dequeue(r) || r.id != expected[i])
        {
            cout << "wrap around order failed" << endl;
            failed++;
        }
    }

    if (!queue.is_empty() || queue.size() != 0)
    {
        cout << "empty after drain failed" << endl;
        failed++;
    }

    for (int round = 0; round < 100; round++)
    {
        queue.enqueue(make_request(round));
        queue.dequeue(r);
        if (r.id != round)
        {
            cout << "many wraps failed" << endl;
            failed++;
            break;
        }
    }

    if (failed == 0)
    {
        cout << "all circular queue tests passed" << endl;
    }
    return failed;
}
