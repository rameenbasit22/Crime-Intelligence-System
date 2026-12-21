#ifndef USER_H
#define USER_H
#include <cstdint>

struct User
{
    int32_t user_id;
    char username[32];
    char salt[17];
    char password_hash[65];
    int32_t role;
    uint8_t active;
};
#endif
