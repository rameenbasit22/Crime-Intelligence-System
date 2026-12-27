#include "user_storage.h"
#include "file_header.h"
#include <cstring>
#include <fstream>
using namespace std;

static const char *MAGIC = "USER";
static const int32_t VERSION = 1;
static const int HEADER_SIZE = sizeof(FileHeader);

static bool file_exists(const char *filename)
{
    ifstream in(filename, ios::binary);
    return in.is_open();
}

static bool read_count(const char *filename, int32_t &count)
{
    ifstream in(filename, ios::binary);
    if (!in.is_open())
    {
        return false;
    }
    return read_header(in, MAGIC, VERSION, count);
}

static bool write_count(fstream &file, int32_t count)
{
    FileHeader h;
    memcpy(h.magic, MAGIC, 4);
    h.version = VERSION;
    h.count = count;
    file.seekp(0);
    file.write((char *)&h, sizeof(h));
    return file.good();
}

bool UserStorage::append_user(const User &user, const char *filename)
{
    int32_t count = 0;
    if (file_exists(filename))
    {
        if (!read_count(filename, count))
        {
            return false;
        }
    }
    else
    {
        ofstream create(filename, ios::binary);
        if (!create.is_open() || !write_header(create, MAGIC, VERSION, 0))
        {
            return false;
        }
        create.close();
    }

    fstream file(filename, ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        return false;
    }
    file.seekp(HEADER_SIZE + (long long)count * sizeof(User));
    file.write((char *)&user, sizeof(User));
    if (!file.good())
    {
        return false;
    }
    return write_count(file, count + 1);
}

bool UserStorage::read_user(int index, User &user, const char *filename)
{
    int32_t count = 0;
    if (!read_count(filename, count) || index < 0 || index >= count)
    {
        return false;
    }
    ifstream in(filename, ios::binary);
    in.seekg(HEADER_SIZE + (long long)index * sizeof(User));
    in.read((char *)&user, sizeof(User));
    return in.good();
}

bool UserStorage::update_user(int index, const User &user, const char *filename)
{
    int32_t count = 0;
    if (!read_count(filename, count) || index < 0 || index >= count)
    {
        return false;
    }
    fstream file(filename, ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        return false;
    }
    file.seekp(HEADER_SIZE + (long long)index * sizeof(User));
    file.write((char *)&user, sizeof(User));
    return file.good();
}

bool UserStorage::load_users(vector<User> &users, const char *filename)
{
    int32_t count = 0;
    if (!read_count(filename, count))
    {
        return false;
    }
    ifstream in(filename, ios::binary);
    in.seekg(HEADER_SIZE);
    users.clear();
    for (int i = 0; i < count; i++)
    {
        User u;
        in.read((char *)&u, sizeof(User));
        if (!in.good())
        {
            return false;
        }
        users.push_back(u);
    }
    return true;
}
