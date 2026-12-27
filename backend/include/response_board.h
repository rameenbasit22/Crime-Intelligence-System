#ifndef RESPONSE_BOARD_H
#define RESPONSE_BOARD_H
#include <condition_variable>
#include <mutex>
#include <string>
#include <vector>
using namespace std;

struct Reply
{
    int status;
    string body;
};

class ResponseBoard
{
public:
    ResponseBoard();

    int new_ticket();
    void put(int id, const Reply &reply);
    bool wait(int id, Reply &reply, int seconds);

private:
    struct Entry
    {
        int id;
        Reply reply;
    };

    mutex lock;
    condition_variable arrived;
    vector<Entry> replies;
    int last_ticket;

    int find_entry(int id);
};
#endif
