#ifndef AUTH_H
#define AUTH_H
#include <string>
using namespace std;

string make_salt();
string hash_password(const string &password, const string &salt);
string make_token();
#endif
