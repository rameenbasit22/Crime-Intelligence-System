#include "auth.h"
#include <cstdint>
#include <random>
using namespace std;

static string random_hex(int length)
{
    static random_device rd;
    const char *hex = "0123456789abcdef";
    string out;
    for (int i = 0; i < length; i++)
    {
        out = out + hex[rd() % 16];
    }
    return out;
}

string make_salt()
{
    return random_hex(16);
}

string hash_password(const string &password, const string &salt)
{
    string text = salt + password;
    uint64_t h = 14695981039346656037ULL;
    for (int round = 0; round < 1000; round++)
    {
        for (size_t i = 0; i < text.size(); i++)
        {
            h = h ^ (unsigned char)text[i];
            h = h * 1099511628211ULL;
        }
    }

    const char *hex = "0123456789abcdef";
    string out;
    for (int i = 15; i >= 0; i--)
    {
        out = out + hex[(h >> (i * 4)) & 0xf];
    }
    return out;
}

string make_token()
{
    return random_hex(32);
}
