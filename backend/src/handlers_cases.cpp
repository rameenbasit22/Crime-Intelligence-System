#include "server_http.h"
#include "httplib.h"
using namespace std;

void handle_add_case(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!begin_write(req, res, user))
    {
        return;
    }
    CaseInput input;
    if (!read_case_input(req, res, input) || !spend_action(res, user))
    {
        return;
    }

    Request job;
    job.id = board.new_ticket();
    job.user_id = user.user_id;
    job.action = "add_case";
    job.body = input_text(input);
    run_job(res, job);
}

void handle_update_case(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!begin_write(req, res, user))
    {
        return;
    }
    CaseInput input;
    if (!read_case_input(req, res, input) || !spend_action(res, user))
    {
        return;
    }

    Request job;
    job.id = board.new_ticket();
    job.user_id = user.user_id;
    job.action = "update_case";
    job.body = req.matches[1].str() + "\n" + input_text(input);
    run_job(res, job);
}

void handle_delete_case(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!begin_write(req, res, user) || !spend_action(res, user))
    {
        return;
    }

    Request job;
    job.id = board.new_ticket();
    job.user_id = user.user_id;
    job.action = "delete_case";
    job.body = req.matches[1].str();
    run_job(res, job);
}

void handle_undo_case(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!begin_write(req, res, user) || !spend_action(res, user))
    {
        return;
    }

    Request job;
    job.id = board.new_ticket();
    job.user_id = user.user_id;
    job.action = "undo_case";
    job.body = "";
    run_job(res, job);
}

void handle_get_case(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_user(req, res, user))
    {
        return;
    }

    CrimeCase found;
    if (!cases.get(stoi(req.matches[1].str()), found))
    {
        send_json(res, 404, fail_json("Case not found"));
        return;
    }
    send_json(res, 200, "{\"ok\":true,\"case\":" + case_json(found) + "}");
}

void handle_list_cases(const httplib::Request &req, httplib::Response &res)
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

    int sort_option = SORT_BY_ID;
    string sort = req.get_param_value("sort");
    if (sort == "severity")
    {
        sort_option = SORT_BY_SEVERITY;
    }
    else if (sort == "priority")
    {
        sort_option = SORT_BY_PRIORITY;
    }
    else if (sort == "date")
    {
        sort_option = SORT_BY_DATE;
    }
    else if (sort != "" && sort != "id")
    {
        send_json(res, 400, fail_json("sort must be id, severity, priority or date"));
        return;
    }

    vector<CrimeCase> list;
    cases.list(sort_option, limit, list);

    string body = "{\"ok\":true,\"cases\":[";
    for (size_t i = 0; i < list.size(); i++)
    {
        if (i > 0)
        {
            body = body + ",";
        }
        body = body + case_json(list[i]);
    }
    send_json(res, 200, body + "]}");
}

void handle_urgent_cases(const httplib::Request &req, httplib::Response &res)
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

    int threshold = config.value(PRIORITY_THRESHOLD);
    vector<CrimeCase> candidates;
    cases.urgent_candidates(threshold, candidates);

    vector<HeapItem> items;
    for (size_t i = 0; i < candidates.size(); i++)
    {
        HeapItem item;
        item.case_id = candidates[i].case_id;
        item.severity = candidates[i].severity;
        item.priority = candidates[i].priority;
        items.push_back(item);
    }

    UrgentHeap heap;
    heap.build(items);

    string body = "{\"ok\":true,\"threshold\":" + to_string(threshold) + ",\"cases\":[";
    HeapItem top;
    int shown = 0;
    while (shown < limit && heap.remove_max(top))
    {
        CrimeCase found;
        if (cases.get(top.case_id, found))
        {
            if (shown > 0)
            {
                body = body + ",";
            }
            body = body + case_json(found);
            shown++;
        }
    }
    send_json(res, 200, body + "]}");
}