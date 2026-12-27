#ifndef AUTH_SERVICE_H
#define AUTH_SERVICE_H
#include "hash_table.h"
#include "user.h"
#include <mutex>
#include <string>
#include <vector>
using namespace std;

const int ROLE_INVESTIGATOR = 0;
const int ROLE_ADMIN = 1;

struct AuthResult
{
    bool ok;
    int status;
    string message;
    string token;
    int user_id;
    int role;
};

class AuthService
{
public:
    AuthService(const string &users_file);

    bool load();
    static string check_credentials(const string &username, const string &password);
    AuthResult signup(const string &username, const string &password);
    AuthResult login(const string &username, const string &password);
    bool logout(const string &token);
    bool check_token(const string &token, User &user);
    int user_count();
    string username_of(int user_id);
    int role_of(int user_id);

private:
    string file;
    vector<User> users;
    HashTable by_name;
    HashTable sessions;
    mutex lock;
};
#endif
