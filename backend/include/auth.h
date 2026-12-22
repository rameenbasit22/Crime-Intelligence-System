#ifndef AUTH_H
#define AUTH_H
#include <string>

std::string make_salt();
std::string hash_password(const std::string &password, const std::string &salt);
std::string make_token();
#endif
