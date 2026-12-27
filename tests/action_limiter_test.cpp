#include "action_limiter.h"
#include <iostream>
using namespace std;

int main()
{
    int failed = 0;
    ActionLimiter limiter;
    long long now = 1000;

    LimitResult r = limiter.use(1, now, 3, 60);
    if (!r.allowed || r.remaining != 2 || r.resets_in_seconds != 3600)
    {
        cout << "first action failed" << endl;
        failed++;
    }
    limiter.use(1, now + 10, 3, 60);
    r = limiter.use(1, now + 20, 3, 60);
    if (!r.allowed || r.remaining != 0)
    {
        cout << "third action failed" << endl;
        failed++;
    }

    r = limiter.use(1, now + 30, 3, 60);
    if (r.allowed || r.remaining != 0 || r.resets_in_seconds != 3570)
    {
        cout << "limit reached failed" << endl;
        failed++;
    }

    r = limiter.use(2, now + 30, 3, 60);
    if (!r.allowed || r.remaining != 2)
    {
        cout << "other user failed" << endl;
        failed++;
    }

    r = limiter.use(1, now + 3599, 3, 60);
    if (r.allowed)
    {
        cout << "reset too early failed" << endl;
        failed++;
    }
    r = limiter.use(1, now + 3600, 3, 60);
    if (!r.allowed || r.remaining != 2)
    {
        cout << "reset after window failed" << endl;
        failed++;
    }

    r = limiter.use(1, now + 3700, 5, 60);
    if (!r.allowed || r.remaining != 3)
    {
        cout << "raise limit live failed" << endl;
        failed++;
    }
    r = limiter.use(1, now + 3800, 2, 60);
    if (r.allowed)
    {
        cout << "lower limit live failed" << endl;
        failed++;
    }

    r = limiter.use(1, now + 3600 + 3600, 2, 1);
    if (!r.allowed || r.resets_in_seconds != 60)
    {
        cout << "change window failed" << endl;
        failed++;
    }

    if (failed == 0)
    {
        cout << "all action limiter tests passed" << endl;
    }
    return failed;
}
