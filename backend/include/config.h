#ifndef CONFIG_H
#define CONFIG_H
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>
using namespace std;

const int SETTING_COUNT = 9;

enum SettingId
{
    MAX_ACTIONS = 0,
    WINDOW_MINUTES = 1,
    MAX_CASES = 2,
    MAX_SUSPECTS = 3,
    MAX_EVIDENCE = 4,
    MAX_ACTIVE = 5,
    PRIORITY_THRESHOLD = 6,
    POLL_SECONDS = 7,
    LOCKED = 8
};

struct Config
{
    int32_t values[SETTING_COUNT];
};

struct SettingChange
{
    string name;
    string value;
};

class ConfigStore
{
public:
    ConfigStore(const string &config_file);

    bool load();
    Config get();
    int value(int setting);
    string update(const vector<SettingChange> &changes);
    static Config defaults();
    static string to_json(const Config &config);

private:
    string file;
    Config current;
    mutex lock;

    bool save(const Config &config);
};
#endif
