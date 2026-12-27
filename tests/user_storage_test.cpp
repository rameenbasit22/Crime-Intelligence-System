#include "auth.h"
#include "user_storage.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
using namespace std;

static User make_user(int id, const char *name, const char *password, int role)
{
    User u;
    memset(&u, 0, sizeof(u));
    u.user_id = id;
    strncpy(u.username, name, 31);
    string salt = make_salt();
    strncpy(u.salt, salt.c_str(), 16);
    string hash = hash_password(password, salt);
    strncpy(u.password_hash, hash.c_str(), 64);
    u.role = role;
    u.active = 1;
    return u;
}

int main()
{
    int failed = 0;

    string a = hash_password("pass123", "aaaaaaaaaaaaaaaa");
    string b = hash_password("pass123", "bbbbbbbbbbbbbbbb");
    if (a == b || a == "pass123" || a != hash_password("pass123", "aaaaaaaaaaaaaaaa"))
    {
        cout << "salt failed" << endl;
        failed++;
    }

    const char *file = "users_test.bin";
    remove(file);
    UserStorage::append_user(make_user(1, "admin", "adminpass", 1), file);
    UserStorage::append_user(make_user(2, "rameen", "pw2", 0), file);

    User u;
    if (!UserStorage::read_user(1, u, file) || string(u.username) != "rameen")
    {
        cout << "read_user failed" << endl;
        failed++;
    }

    u.active = 0;
    UserStorage::update_user(1, u, file);

    vector<User> all;
    if (!UserStorage::load_users(all, file) || all.size() != 2 || all[1].active != 0 ||
        all[0].role != 1)
    {
        cout << "load_users failed" << endl;
        failed++;
    }

    if (UserStorage::read_user(5, u, file))
    {
        cout << "bad index failed" << endl;
        failed++;
    }

    {
        ofstream broken(file, ios::binary | ios::trunc);
        broken << "NOPE garbage";
    }
    if (UserStorage::append_user(make_user(3, "third", "pw3pw3", 0), file))
    {
        cout << "append to damaged file failed" << endl;
        failed++;
    }
    ifstream check(file, ios::binary | ios::ate);
    if (!check.is_open() || check.tellg() != 12)
    {
        cout << "damaged file was overwritten failed" << endl;
        failed++;
    }
    check.close();

    remove(file);
    if (failed == 0)
    {
        cout << "all user storage tests passed" << endl;
    }
    return failed;
}
