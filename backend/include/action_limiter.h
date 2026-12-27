#ifndef ACTION_LIMITER_H
#define ACTION_LIMITER_H
#include "hash_table.h"
#include <mutex>
#include <vector>
using namespace std;

struct LimitResult
{
    bool allowed;
    int remaining;
    long long resets_in_seconds;
};

class ActionLimiter
{
public:
    LimitResult use(int user_id, long long now, int max_actions, int window_minutes);

private:
    struct Window
    {
        int count;
        long long start;
    };

    vector<Window> windows;
    HashTable index;
    mutex lock;
};
#endif
