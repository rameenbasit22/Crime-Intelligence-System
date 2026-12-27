#include "response_board.h"
#include <chrono>
using namespace std;

ResponseBoard::ResponseBoard()
{
    last_ticket = 0;
}

int ResponseBoard::new_ticket()
{
    unique_lock<mutex> guard(lock);
    last_ticket++;
    return last_ticket;
}

int ResponseBoard::find_entry(int id)
{
    for (size_t i = 0; i < replies.size(); i++)
    {
        if (replies[i].id == id)
        {
            return (int)i;
        }
    }
    return -1;
}

void ResponseBoard::put(int id, const Reply &reply)
{
    {
        unique_lock<mutex> guard(lock);
        Entry entry;
        entry.id = id;
        entry.reply = reply;
        replies.push_back(entry);
    }
    arrived.notify_all();
}

bool ResponseBoard::wait(int id, Reply &reply, int seconds)
{
    unique_lock<mutex> guard(lock);
    chrono::steady_clock::time_point deadline = chrono::steady_clock::now() + chrono::seconds(seconds);

    while (find_entry(id) == -1)
    {
        if (arrived.wait_until(guard, deadline) == cv_status::timeout && find_entry(id) == -1)
        {
            return false;
        }
    }

    int position = find_entry(id);
    reply = replies[position].reply;
    replies.erase(replies.begin() + position);
    return true;
}
