#include "auth_service.h"
#include "auth.h"
#include "user_storage.h"
#include <cstring>
#include <fstream>
using namespace std;

static AuthResult make_result(bool ok, int status, const string &message)
{
    AuthResult r;
    r.ok = ok;
    r.status = status;
    r.message = message;
    r.token = "";
    r.user_id = 0;
    r.role = ROLE_INVESTIGATOR;
    return r;
}

AuthService::AuthService(const string &users_file)
{
    file = users_file;
}

bool AuthService::load()
{
    unique_lock<mutex> guard(lock);
    users.clear();

    ifstream probe(file, ios::binary);
    if (!probe.is_open())
    {
        return true;
    }
    probe.close();

    if (!UserStorage::load_users(users, file.c_str()))
    {
        users.clear();
        return false;
    }

    for (size_t i = 0; i < users.size(); i++)
    {
        by_name.insert(users[i].username, (int)i);
    }
    return true;
}

string AuthService::check_credentials(const string &username, const string &password)
{
    if (username.size() < 3 || username.size() > 31)
    {
        return "Username must be 3 to 31 characters long";
    }
    for (size_t i = 0; i < username.size(); i++)
    {
        char c = username[i];
        bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool digit = c >= '0' && c <= '9';
        if (!letter && !digit && c != '_')
        {
            return "Username can only use letters, digits and underscores";
        }
    }
    if (password.size() < 6 || password.size() > 63)
    {
        return "Password must be 6 to 63 characters long";
    }
    for (size_t i = 0; i < password.size(); i++)
    {
        if ((unsigned char)password[i] < 32)
        {
            return "Password contains an invalid character";
        }
    }
    return "";
}

AuthResult AuthService::signup(const string &username, const string &password)
{
    string problem = check_credentials(username, password);
    if (problem != "")
    {
        return make_result(false, 400, problem);
    }

    unique_lock<mutex> guard(lock);
    int existing = 0;
    if (by_name.find(username, existing))
    {
        return make_result(false, 409, "That username is already taken");
    }

    User u;
    memset(&u, 0, sizeof(u));
    u.user_id = (int)users.size() + 1;
    strncpy(u.username, username.c_str(), 31);
    string salt = make_salt();
    strncpy(u.salt, salt.c_str(), 16);
    string hash = hash_password(password, salt);
    strncpy(u.password_hash, hash.c_str(), 64);
    if (users.empty())
    {
        u.role = ROLE_ADMIN;
    }
    else
    {
        u.role = ROLE_INVESTIGATOR;
    }
    u.active = 1;

    if (!UserStorage::append_user(u, file.c_str()))
    {
        return make_result(false, 500, "Could not save the account, please try again");
    }

    users.push_back(u);
    by_name.insert(username, (int)users.size() - 1);

    AuthResult r = make_result(true, 201, "Account created");
    r.user_id = u.user_id;
    r.role = u.role;
    return r;
}

AuthResult AuthService::login(const string &username, const string &password)
{
    unique_lock<mutex> guard(lock);
    int index = 0;
    if (!by_name.find(username, index))
    {
        return make_result(false, 401, "Wrong username or password");
    }

    const User &u = users[index];
    if (!u.active || hash_password(password, u.salt) != string(u.password_hash))
    {
        return make_result(false, 401, "Wrong username or password");
    }

    string token = make_token();
    sessions.insert(token, index);

    AuthResult r = make_result(true, 200, "Logged in");
    r.token = token;
    r.user_id = u.user_id;
    r.role = u.role;
    return r;
}

bool AuthService::logout(const string &token)
{
    unique_lock<mutex> guard(lock);
    return sessions.remove(token);
}

bool AuthService::check_token(const string &token, User &user)
{
    unique_lock<mutex> guard(lock);
    int index = 0;
    if (!sessions.find(token, index))
    {
        return false;
    }
    if (!users[index].active)
    {
        return false;
    }
    user = users[index];
    return true;
}

int AuthService::user_count()
{
    unique_lock<mutex> guard(lock);
    return (int)users.size();
}

string AuthService::username_of(int user_id)
{
    unique_lock<mutex> guard(lock);
    if (user_id < 1 || user_id > (int)users.size())
    {
        return "";
    }
    return users[user_id - 1].username;
}

int AuthService::role_of(int user_id)
{
    unique_lock<mutex> guard(lock);
    if (user_id < 1 || user_id > (int)users.size())
    {
        return -1;
    }
    return users[user_id - 1].role;
}
