#include "response_board.h"
#include <iostream>
#include <thread>
using namespace std;

static Reply make_reply(int status, const string &body)
{
    Reply r;
    r.status = status;
    r.body = body;
    return r;
}

int main()
{
    int failed = 0;
    ResponseBoard board;
    Reply r;

    board.put(3, make_reply(200, "three"));
    board.put(1, make_reply(201, "one"));
    board.put(2, make_reply(409, "two"));

    if (!board.wait(2, r, 1) || r.status != 409 || r.body != "two")
    {
        cout << "wait out of order failed" << endl;
        failed++;
    }
    if (!board.wait(1, r, 1) || r.status != 201 || r.body != "one")
    {
        cout << "wait first failed" << endl;
        failed++;
    }
    if (!board.wait(3, r, 1) || r.body != "three")
    {
        cout << "wait last failed" << endl;
        failed++;
    }
    if (board.wait(3, r, 1))
    {
        cout << "reply given twice failed" << endl;
        failed++;
    }
    if (board.wait(99, r, 1))
    {
        cout << "timeout failed" << endl;
        failed++;
    }

    thread later([&board]() {
        this_thread::sleep_for(chrono::milliseconds(200));
        board.put(7, make_reply(200, "late"));
    });
    if (!board.wait(7, r, 3) || r.body != "late")
    {
        cout << "wait for later reply failed" << endl;
        failed++;
    }
    later.join();

    int first = board.new_ticket();
    int second = board.new_ticket();
    if (first != 1 || second != 2)
    {
        cout << "tickets failed" << endl;
        failed++;
    }

    if (failed == 0)
    {
        cout << "all response board tests passed" << endl;
    }
    return failed;
}
