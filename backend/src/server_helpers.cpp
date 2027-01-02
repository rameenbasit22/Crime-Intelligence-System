#include "server_state.h"
#include <ctime>
#include <iostream>
using namespace std;

AuthService auth("users.bin");
ConfigStore config("config.bin");
HistoryLog history("history.bin");
ArchiveStore archives("archive.bin");
CaseService cases("cases.bin", "index.bin");
UndoStack undo;
ActionLimiter limiter;
ResponseBoard board;
RequestWorker *worker = nullptr;
string allowed_origin = "*";
bool test_routes_on = false;

string json_escape(const string &text)
{
    string out;
    for (size_t i = 0; i < text.size(); i++)
    {
        char c = text[i];
        if (c == '"' || c == '\\')
        {
            out = out + '\\' + c;
        }
        else if ((unsigned char)c < 32)
        {
            out = out + ' ';
        }
        else
        {
            out = out + c;
        }
    }
    return out;
}

string fail_json(const string &message)
{
    return "{\"ok\":false,\"error\":\"" + json_escape(message) + "\"}";
}

string role_name(int role)
{
    if (role == ROLE_ADMIN)
    {
        return "admin";
    }
    return "investigator";
}

string action_name(int action)
{
    if (action == ACTION_SIGNUP)
    {
        return "signup";
    }
    if (action == ACTION_CONFIG)
    {
        return "config";
    }
    if (action == ACTION_ADD)
    {
        return "add";
    }
    if (action == ACTION_UPDATE)
    {
        return "update";
    }
    if (action == ACTION_DELETE)
    {
        return "delete";
    }
    if (action == ACTION_UNDO)
    {
        return "undo";
    }
    if (action == ACTION_ARCHIVE)
    {
        return "archive";
    }
    return "other";
}

string record_name(int record)
{
    if (record == RECORD_USER)
    {
        return "user";
    }
    if (record == RECORD_CONFIG)
    {
        return "config";
    }
    if (record == RECORD_CASE)
    {
        return "case";
    }
    if (record == RECORD_SUSPECT)
    {
        return "suspect";
    }
    if (record == RECORD_EVIDENCE)
    {
        return "evidence";
    }
    if (record == RECORD_RELATIONSHIP)
    {
        return "relationship";
    }
    if (record == RECORD_ARCHIVE)
    {
        return "archive";
    }
    return "other";
}

vector<string> split_lines(const string &text)
{
    vector<string> parts;
    size_t start = 0;
    while (true)
    {
        size_t end = text.find('\n', start);
        if (end == string::npos)
        {
            parts.push_back(text.substr(start));
            return parts;
        }
        parts.push_back(text.substr(start, end - start));
        start = end + 1;
    }
}

string case_json(const CrimeCase &c)
{
    string owner = auth.username_of(cases.owner_of(c.case_id));
    return "{\"id\":" + to_string(c.case_id) + ",\"crime_type\":\"" + json_escape(c.crime_type) +
           "\",\"location\":\"" + json_escape(c.location) + "\",\"date\":\"" + json_escape(c.date) +
           "\",\"description\":\"" + json_escape(c.description) + "\",\"severity\":" + to_string(c.severity) +
           ",\"priority\":" + to_string(c.priority) + ",\"owner\":\"" + json_escape(owner) + "\"}";
}

void write_history(int user_id, int action, int record_type, int record_id, const string &summary)
{
    if (!history.record(user_id, action, record_type, record_id, summary, time(nullptr)))
    {
        cout << "warning: could not write to history.bin" << endl;
    }
}

string archive_json(const ArchiveInfo &info)
{
    return "{\"id\":" + to_string(info.archive_id) + ",\"time\":" + to_string((long long)info.timestamp) +
           ",\"created_by\":\"" + json_escape(auth.username_of(info.created_by)) + "\",\"original_size\":" +
           to_string(info.original_size) + ",\"stored_size\":" + to_string(info.stored_size) + "}";
}

bool locked_now()
{
    return config.value(LOCKED) == 1;
}

string history_entry_json(const HistoryEntry &e)
{
    string who = auth.username_of(e.user_id);
    if (who == "")
    {
        who = "unknown";
    }
    return "{\"id\":" + to_string(e.entry_id) + ",\"time\":" + to_string((long long)e.timestamp) +
           ",\"user\":\"" + json_escape(who) + "\",\"action\":\"" + action_name(e.action_type) +
           "\",\"record_type\":\"" + record_name(e.record_type) + "\",\"record_id\":" + to_string(e.record_id) +
           ",\"summary\":\"" + json_escape(e.summary) + "\"}";
}

bool read_whole_number(const string &text, long long &value)
{
    if (text.empty() || text.size() > 12)
    {
        return false;
    }
    for (size_t i = 0; i < text.size(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }
    }
    value = stoll(text);
    return true;
}

string entries_json(const vector<HistoryEntry> &entries)
{
    string body = "{\"ok\":true,\"entries\":[";
    for (size_t i = 0; i < entries.size(); i++)
    {
        if (i > 0)
        {
            body = body + ",";
        }
        body = body + history_entry_json(entries[i]);
    }
    return body + "]}";
}