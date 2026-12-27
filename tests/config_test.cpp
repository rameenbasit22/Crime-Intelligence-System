#include "config.h"
#include <cstdio>
#include <fstream>
#include <iostream>
using namespace std;

static SettingChange change(const string &name, const string &value)
{
    SettingChange c;
    c.name = name;
    c.value = value;
    return c;
}

static long file_size(const char *name)
{
    ifstream in(name, ios::binary | ios::ate);
    if (!in.is_open())
    {
        return -1;
    }
    return (long)in.tellg();
}

int main()
{
    int failed = 0;
    const char *file = "config_test.bin";
    remove(file);

    {
        ConfigStore store(file);
        if (!store.load() || file_size(file) != 12 + (long)sizeof(Config))
        {
            cout << "create defaults failed" << endl;
            failed++;
        }

        Config c = store.get();
        if (c.values[MAX_ACTIONS] != 20 || c.values[WINDOW_MINUTES] != 60 || c.values[PRIORITY_THRESHOLD] != 7 ||
            c.values[POLL_SECONDS] != 2 || c.values[LOCKED] != 0)
        {
            cout << "default values failed" << endl;
            failed++;
        }

        vector<SettingChange> good;
        good.push_back(change("max_actions", "5"));
        good.push_back(change("locked", "1"));
        if (store.update(good) != "" || store.value(MAX_ACTIONS) != 5 || store.value(LOCKED) != 1)
        {
            cout << "valid update failed" << endl;
            failed++;
        }

        vector<SettingChange> mixed;
        mixed.push_back(change("max_cases", "200"));
        mixed.push_back(change("window_minutes", "0"));
        if (store.update(mixed) == "" || store.value(MAX_CASES) != 100)
        {
            cout << "all or nothing failed" << endl;
            failed++;
        }

        vector<SettingChange> unknown;
        unknown.push_back(change("colour", "3"));
        vector<SettingChange> text;
        text.push_back(change("max_actions", "abc"));
        vector<SettingChange> negative;
        negative.push_back(change("max_actions", "-4"));
        vector<SettingChange> huge;
        huge.push_back(change("max_actions", "999999999999"));
        vector<SettingChange> none;
        if (store.update(unknown) == "" || store.update(text) == "" || store.update(negative) == "" ||
            store.update(huge) == "" || store.update(none) == "")
        {
            cout << "bad input accepted failed" << endl;
            failed++;
        }
        if (store.value(MAX_ACTIONS) != 5)
        {
            cout << "bad input changed a value failed" << endl;
            failed++;
        }
    }

    {
        ConfigStore again(file);
        if (!again.load() || again.value(MAX_ACTIONS) != 5 || again.value(LOCKED) != 1 || again.value(MAX_CASES) != 100)
        {
            cout << "reload after restart failed" << endl;
            failed++;
        }
    }

    {
        ofstream broken(file, ios::binary | ios::trunc);
        broken << "NOPE and some garbage bytes here";
        broken.close();
        ConfigStore damaged(file);
        if (damaged.load())
        {
            cout << "damaged file accepted failed" << endl;
            failed++;
        }
    }

    remove(file);
    if (failed == 0)
    {
        cout << "all config tests passed" << endl;
    }
    return failed;
}
