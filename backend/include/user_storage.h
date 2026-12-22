#ifndef USER_STORAGE_H
#define USER_STORAGE_H
#include "user.h"
#include <vector>
using namespace std;

class UserStorage
{
public:
    static bool append_user(const User &user, const char *filename);
    static bool read_user(int index, User &user, const char *filename);
    static bool update_user(int index, const User &user, const char *filename);
    static bool load_users(vector<User> &users, const char *filename);
};
#endif
