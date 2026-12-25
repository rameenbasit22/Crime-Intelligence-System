#ifndef REQUEST_H
#define REQUEST_H
#include <string>
using namespace std;

struct Request
{
    int id;
    int user_id;
    string action;
    string body;
};
#endif
