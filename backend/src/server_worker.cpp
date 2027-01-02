#include "server_state.h"
#include <ctime>
#include <iostream>
using namespace std;

void process_signup(Request &job, Reply &reply)
{
    size_t split = job.body.find('\n');
    string username = job.body.substr(0, split);
    string password = job.body.substr(split + 1);

    AuthResult result = auth.signup(username, password);
    reply.status = result.status;
    if (!result.ok)
    {
        reply.body = fail_json(result.message);
        return;
    }

    write_history(result.user_id, ACTION_SIGNUP, RECORD_USER, result.user_id, "Account created: " + username);
    reply.body = "{\"ok\":true,\"user_id\":" + to_string(result.user_id) + ",\"role\":\"" + role_name(result.role) + "\"}";
}

void process_update_config(Request &job, Reply &reply)
{
    vector<SettingChange> changes;
    size_t start = 0;
    while (start < job.body.size())
    {
        size_t end = job.body.find('\n', start);
        string line = job.body.substr(start, end - start);
        size_t equals = line.find('=');
        if (equals != string::npos)
        {
            SettingChange change;
            change.name = line.substr(0, equals);
            change.value = line.substr(equals + 1);
            changes.push_back(change);
        }
        start = end + 1;
    }

    string problem = config.update(changes);
    if (problem != "")
    {
        reply.status = 400;
        reply.body = fail_json(problem);
        return;
    }

    string names;
    for (size_t i = 0; i < changes.size(); i++)
    {
        if (i > 0)
        {
            names = names + ", ";
        }
        names = names + changes[i].name;
    }
    write_history(job.user_id, ACTION_CONFIG, RECORD_CONFIG, 0, "Changed settings: " + names);

    reply.status = 200;
    reply.body = "{\"ok\":true,\"config\":" + ConfigStore::to_json(config.get()) + "}";
}

string format_time(long long seconds)
{
    time_t moment = (time_t)seconds;
    struct tm parts;
    gmtime_r(&moment, &parts);
    char buffer[32];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &parts);
    return buffer;
}

string make_report()
{
    vector<HistoryEntry> entries;
    history.between(0, 99999999999LL, history.count(), entries);

    string report = "Investigation history report\n";
    report = report + "Entries: " + to_string(entries.size()) + "\n\n";
    for (size_t i = 0; i < entries.size(); i++)
    {
        const HistoryEntry &e = entries[i];
        string who = auth.username_of(e.user_id);
        if (who == "")
        {
            who = "unknown";
        }
        report = report + "#" + to_string(e.entry_id) + " | " + format_time(e.timestamp) + " | " + who + " | " +
                 action_name(e.action_type) + " " + record_name(e.record_type) + " " + to_string(e.record_id) +
                 " | " + e.summary + "\n";
    }
    return report;
}

void process_archive(Request &job, Reply &reply)
{
    ArchiveInfo info;
    if (!archives.create(make_report(), job.user_id, time(nullptr), info))
    {
        reply.status = 500;
        reply.body = fail_json("Could not save the archive, please try again");
        return;
    }

    write_history(job.user_id, ACTION_ARCHIVE, RECORD_ARCHIVE, info.archive_id, "Archived history report " + to_string(info.archive_id));
    reply.status = 201;
    reply.body = "{\"ok\":true,\"archive\":" + archive_json(info) + "}";
}

CaseInput input_from_fields(const vector<string> &fields, size_t first)
{
    CaseInput input;
    input.crime_type = fields[first];
    input.location = fields[first + 1];
    input.date = fields[first + 2];
    input.description = fields[first + 3];
    input.severity = stoi(fields[first + 4]);
    input.priority = stoi(fields[first + 5]);
    return input;
}

bool may_change_case(int case_id, int user_id)
{
    return auth.role_of(user_id) == ROLE_ADMIN || cases.owner_of(case_id) == user_id;
}

void process_add_case(Request &job, Reply &reply)
{
    CaseInput input = input_from_fields(split_lines(job.body), 0);
    int threshold = config.value(PRIORITY_THRESHOLD);

    int owned = cases.count_owned(job.user_id, 0, 0);
    if (owned >= config.value(MAX_CASES))
    {
        reply.status = 403;
        reply.body = fail_json("You already have " + to_string(owned) + " cases, the limit is " + to_string(config.value(MAX_CASES)));
        return;
    }
    int urgent = cases.count_owned(job.user_id, threshold, 0);
    if (input.severity >= threshold && urgent >= config.value(MAX_ACTIVE))
    {
        reply.status = 403;
        reply.body = fail_json("You already have " + to_string(urgent) + " urgent cases, the limit is " + to_string(config.value(MAX_ACTIVE)));
        return;
    }

    CrimeCase created;
    if (cases.add(input, job.user_id, created) != CASE_OK)
    {
        reply.status = 500;
        reply.body = fail_json("Could not save the case, please try again");
        return;
    }

    UndoEntry entry;
    entry.action = UNDO_ADD;
    entry.user_id = job.user_id;
    entry.case_id = created.case_id;
    entry.before = created;
    undo.push(entry);

    write_history(job.user_id, ACTION_ADD, RECORD_CASE, created.case_id, "Added case " + to_string(created.case_id) + ": " + created.crime_type);
    reply.status = 201;
    reply.body = "{\"ok\":true,\"case\":" + case_json(created) + "}";
}

void process_update_case(Request &job, Reply &reply)
{
    vector<string> fields = split_lines(job.body);
    int case_id = stoi(fields[0]);
    CaseInput input = input_from_fields(fields, 1);

    CrimeCase existing;
    if (!cases.get(case_id, existing))
    {
        reply.status = 404;
        reply.body = fail_json("Case not found");
        return;
    }
    if (!may_change_case(case_id, job.user_id))
    {
        reply.status = 403;
        reply.body = fail_json("You can only change your own cases");
        return;
    }

    int owner = cases.owner_of(case_id);
    int threshold = config.value(PRIORITY_THRESHOLD);
    int urgent = cases.count_owned(owner, threshold, case_id);
    if (owner != 0 && input.severity >= threshold && urgent >= config.value(MAX_ACTIVE))
    {
        reply.status = 403;
        reply.body = fail_json("The owner already has " + to_string(urgent) + " other urgent cases, the limit is " + to_string(config.value(MAX_ACTIVE)));
        return;
    }

    CrimeCase before;
    CrimeCase after;
    if (cases.update(case_id, input, before, after) != CASE_OK)
    {
        reply.status = 500;
        reply.body = fail_json("Could not save the case, please try again");
        return;
    }

    UndoEntry entry;
    entry.action = UNDO_UPDATE;
    entry.user_id = job.user_id;
    entry.case_id = case_id;
    entry.before = before;
    undo.push(entry);

    write_history(job.user_id, ACTION_UPDATE, RECORD_CASE, case_id, "Updated case " + to_string(case_id));
    reply.status = 200;
    reply.body = "{\"ok\":true,\"case\":" + case_json(after) + "}";
}

void process_delete_case(Request &job, Reply &reply)
{
    int case_id = stoi(job.body);

    CrimeCase existing;
    if (!cases.get(case_id, existing))
    {
        reply.status = 404;
        reply.body = fail_json("Case not found");
        return;
    }
    if (!may_change_case(case_id, job.user_id))
    {
        reply.status = 403;
        reply.body = fail_json("You can only delete your own cases");
        return;
    }

    CrimeCase before;
    if (cases.remove(case_id, before) != CASE_OK)
    {
        reply.status = 500;
        reply.body = fail_json("Could not save the change, please try again");
        return;
    }

    UndoEntry entry;
    entry.action = UNDO_DELETE;
    entry.user_id = job.user_id;
    entry.case_id = case_id;
    entry.before = before;
    undo.push(entry);

    write_history(job.user_id, ACTION_DELETE, RECORD_CASE, case_id, "Deleted case " + to_string(case_id));
    reply.status = 200;
    reply.body = "{\"ok\":true}";
}

void process_undo_case(Request &job, Reply &reply)
{
    UndoEntry entry;
    if (!undo.peek(entry))
    {
        reply.status = 404;
        reply.body = fail_json("There is nothing to undo");
        return;
    }
    if (entry.user_id != job.user_id && auth.role_of(job.user_id) != ROLE_ADMIN)
    {
        reply.status = 403;
        reply.body = fail_json("The latest change was made by " + auth.username_of(entry.user_id) + ", only they or an administrator can undo it");
        return;
    }
    undo.pop(entry);

    if (entry.action == UNDO_DELETE)
    {
        reply.status = 409;
        reply.body = fail_json("Deleting a case cannot be undone");
        return;
    }

    int result = CASE_NOT_FOUND;
    string what;
    if (entry.action == UNDO_ADD)
    {
        CrimeCase removed;
        result = cases.remove(entry.case_id, removed);
        what = "Undid adding case " + to_string(entry.case_id);
    }
    else
    {
        result = cases.restore(entry.before);
        what = "Undid the update of case " + to_string(entry.case_id);
    }

    if (result == CASE_NOT_FOUND)
    {
        reply.status = 409;
        reply.body = fail_json("That case was deleted later, so the change cannot be undone");
        return;
    }
    if (result != CASE_OK)
    {
        reply.status = 500;
        reply.body = fail_json("Could not save the change, please try again");
        return;
    }

    write_history(job.user_id, ACTION_UNDO, RECORD_CASE, entry.case_id, what);
    reply.status = 200;
    reply.body = "{\"ok\":true,\"message\":\"" + json_escape(what) + "\"}";
}

void process_request(Request &job)
{
    Reply reply;
    if (job.action == "signup")
    {
        process_signup(job, reply);
    }
    else if (job.action == "update_config")
    {
        process_update_config(job, reply);
    }
    else if (job.action == "archive")
    {
        process_archive(job, reply);
    }
    else if (job.action == "add_case")
    {
        process_add_case(job, reply);
    }
    else if (job.action == "update_case")
    {
        process_update_case(job, reply);
    }
    else if (job.action == "delete_case")
    {
        process_delete_case(job, reply);
    }
    else if (job.action == "undo_case")
    {
        process_undo_case(job, reply);
    }
    else if (job.action == "test_write")
    {
        reply.status = 200;
        reply.body = "{\"ok\":true,\"remaining\":" + job.body + "}";
    }
    else
    {
        reply.status = 400;
        reply.body = fail_json("Unknown action");
    }
    board.put(job.id, reply);
}