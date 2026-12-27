#include "action_limiter.h"
using namespace std;

LimitResult ActionLimiter::use(int user_id, long long now, int max_actions, int window_minutes)
{
    unique_lock<mutex> guard(lock);
    string key = to_string(user_id);
    int position = 0;
    if (!index.find(key, position))
    {
        Window fresh;
        fresh.count = 0;
        fresh.start = now;
        windows.push_back(fresh);
        position = (int)windows.size() - 1;
        index.insert(key, position);
    }

    Window &w = windows[position];
    long long length = (long long)window_minutes * 60;
    if (now - w.start >= length)
    {
        w.count = 0;
        w.start = now;
    }

    LimitResult result;
    result.resets_in_seconds = w.start + length - now;
    if (w.count >= max_actions)
    {
        result.allowed = false;
        result.remaining = 0;
        return result;
    }

    w.count++;
    result.allowed = true;
    result.remaining = max_actions - w.count;
    return result;
}
