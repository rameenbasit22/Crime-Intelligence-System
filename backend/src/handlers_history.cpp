#include "server_http.h"
#include "httplib.h"
using namespace std;

void handle_history(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_user(req, res, user))
    {
        return;
    }

    int limit = 50;
    if (!read_limit(req, res, limit))
    {
        return;
    }

    vector<HistoryEntry> entries;
    history.latest(limit, entries);
    send_json(res, 200, entries_json(entries));
}

void handle_history_search(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_user(req, res, user))
    {
        return;
    }

    int limit = 50;
    if (!read_limit(req, res, limit))
    {
        return;
    }

    long long from = 0;
    long long to = 99999999999LL;
    string from_text = req.get_param_value("from");
    string to_text = req.get_param_value("to");
    if (from_text != "" && !read_whole_number(from_text, from))
    {
        send_json(res, 400, fail_json("from must be a whole number of seconds"));
        return;
    }
    if (to_text != "" && !read_whole_number(to_text, to))
    {
        send_json(res, 400, fail_json("to must be a whole number of seconds"));
        return;
    }
    if (from > to)
    {
        send_json(res, 400, fail_json("from must not be after to"));
        return;
    }

    vector<HistoryEntry> entries;
    history.between(from, to, limit, entries);
    send_json(res, 200, entries_json(entries));
}

void handle_create_archive(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_admin(req, res, user))
    {
        return;
    }
    if (locked_now())
    {
        send_json(res, 423, fail_json("The system is locked for maintenance, no changes are allowed right now"));
        return;
    }

    Request job;
    job.id = board.new_ticket();
    job.user_id = user.user_id;
    job.action = "archive";
    job.body = "";
    run_job(res, job);
}

void handle_list_archives(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_user(req, res, user))
    {
        return;
    }

    vector<ArchiveInfo> infos;
    archives.list(infos);

    string body = "{\"ok\":true,\"archives\":[";
    for (size_t i = 0; i < infos.size(); i++)
    {
        if (i > 0)
        {
            body = body + ",";
        }
        body = body + archive_json(infos[i]);
    }
    body = body + "]}";
    send_json(res, 200, body);
}

void handle_get_archive(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_user(req, res, user))
    {
        return;
    }

    int archive_id = stoi(req.matches[1].str());
    string report;
    if (!archives.read(archive_id, report))
    {
        send_json(res, 404, fail_json("Archive not found"));
        return;
    }
    res.status = 200;
    res.set_content(report, "text/plain; charset=utf-8");
}