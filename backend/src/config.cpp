#include "config.h"
#include "file_header.h"
#include <cstdio>
#include <cstring>
#include <fstream>
using namespace std;

static const char *MAGIC = "CONF";
static const int32_t VERSION = 1;

static const char *NAMES[SETTING_COUNT] = {
    "max_actions", "window_minutes", "max_cases", "max_suspects", "max_evidence",
    "max_active", "priority_threshold", "poll_seconds", "locked"};
static const int DEFAULTS[SETTING_COUNT] = {20, 60, 100, 50, 100, 15, 7, 2, 0};
static const int MINS[SETTING_COUNT] = {1, 1, 1, 1, 1, 1, 1, 1, 0};
static const int MAXS[SETTING_COUNT] = {100000, 10080, 100000, 100000, 100000, 100000, 10, 60, 1};

ConfigStore::ConfigStore(const string &config_file)
{
    file = config_file;
    current = defaults();
}

Config ConfigStore::defaults()
{
    Config c;
    for (int i = 0; i < SETTING_COUNT; i++)
    {
        c.values[i] = DEFAULTS[i];
    }
    return c;
}

bool ConfigStore::load()
{
    unique_lock<mutex> guard(lock);

    ifstream in(file, ios::binary);
    if (!in.is_open())
    {
        current = defaults();
        return save(current);
    }

    int32_t count = 0;
    if (!read_header(in, MAGIC, VERSION, count) || count != 1)
    {
        return false;
    }

    Config loaded;
    in.read((char *)&loaded, sizeof(Config));
    if (!in.good())
    {
        return false;
    }
    for (int i = 0; i < SETTING_COUNT; i++)
    {
        if (loaded.values[i] < MINS[i] || loaded.values[i] > MAXS[i])
        {
            return false;
        }
    }
    current = loaded;
    return true;
}

Config ConfigStore::get()
{
    unique_lock<mutex> guard(lock);
    return current;
}

int ConfigStore::value(int setting)
{
    unique_lock<mutex> guard(lock);
    return current.values[setting];
}

string ConfigStore::update(const vector<SettingChange> &changes)
{
    if (changes.empty())
    {
        return "No settings were given";
    }

    unique_lock<mutex> guard(lock);
    Config updated = current;

    for (size_t c = 0; c < changes.size(); c++)
    {
        const string &name = changes[c].name;
        int setting = -1;
        for (int i = 0; i < SETTING_COUNT; i++)
        {
            if (name == NAMES[i])
            {
                setting = i;
            }
        }
        if (setting == -1)
        {
            return "Unknown setting: " + name;
        }

        const string &text = changes[c].value;
        if (text.empty() || text.size() > 9)
        {
            return "Setting " + name + " must be a whole number";
        }
        for (size_t i = 0; i < text.size(); i++)
        {
            if (text[i] < '0' || text[i] > '9')
            {
                return "Setting " + name + " must be a whole number";
            }
        }

        int number = stoi(text);
        if (number < MINS[setting] || number > MAXS[setting])
        {
            return "Setting " + name + " must be between " + to_string(MINS[setting]) + " and " + to_string(MAXS[setting]);
        }
        updated.values[setting] = number;
    }

    if (!save(updated))
    {
        return "Could not save the settings, please try again";
    }
    current = updated;
    return "";
}

string ConfigStore::to_json(const Config &config)
{
    string out = "{";
    for (int i = 0; i < SETTING_COUNT; i++)
    {
        if (i > 0)
        {
            out = out + ",";
        }
        out = out + "\"" + NAMES[i] + "\":" + to_string(config.values[i]);
    }
    return out + "}";
}

bool ConfigStore::save(const Config &config)
{
    string temp = file + ".tmp";
    {
        ofstream out(temp, ios::binary | ios::trunc);
        if (!out.is_open() || !write_header(out, MAGIC, VERSION, 1))
        {
            return false;
        }
        out.write((const char *)&config, sizeof(Config));
        if (!out.good())
        {
            return false;
        }
    }
    return rename(temp.c_str(), file.c_str()) == 0;
}
