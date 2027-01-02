#include "server_http.h"
#include "httplib.h"
#include <ctime>
using namespace std;

string token_from(const httplib::Request &req)
{
    string header = req.get_header_value("Authorization");
    string prefix = "Bearer ";
    if (header.compare(0, prefix.size(), prefix) == 0)
    {
        return header.substr(prefix.size());
    }
    return "";
}

void send_json(httplib::Response &res, int status, const string &body)
{
    res.status = status;
    res.set_content(body, "application/json");
}

void run_job(httplib::Response &res, const Request &job)
{
    if (!worker->submit(job))
    {
        send_json(res, 503, fail_json("The server is busy, please try again"));
        return;
    }

    Reply reply;
    if (!board.wait(job.id, reply, 5))
    {
        send_json(res, 504, fail_json("The server took too long, please try again"));
        return;
    }
    send_json(res, reply.status, reply.body);
}

bool require_user(const httplib::Request &req, httplib::Response &res, User &user)
{
    if (!auth.check_token(token_from(req), user))
    {
        send_json(res, 401, fail_json("Please log in again"));
        return false;
    }
    return true;
}

bool require_admin(const httplib::Request &req, httplib::Response &res, User &user)
{
    if (!require_user(req, res, user))
    {
        return false;
    }
    if (user.role != ROLE_ADMIN)
    {
        send_json(res, 403, fail_json("Only administrators can do this"));
        return false;
    }
    return true;
}

bool read_limit(const httplib::Request &req, httplib::Response &res, int &limit)
{
    limit = 50;
    string text = req.get_param_value("limit");
    if (text == "")
    {
        return true;
    }

    long long number = 0;
    if (!read_whole_number(text, number))
    {
        send_json(res, 400, fail_json("limit must be a whole number"));
        return false;
    }
    if (number < 1)
    {
        number = 1;
    }
    if (number > 500)
    {
        number = 500;
    }
    limit = (int)number;
    return true;
}

bool begin_write(const httplib::Request &req, httplib::Response &res, User &user)
{
    if (!require_user(req, res, user))
    {
        return false;
    }
    if (locked_now())
    {
        send_json(res, 423, fail_json("The system is locked for maintenance, no changes are allowed right now"));
        return false;
    }
    return true;
}

bool spend_action(httplib::Response &res, const User &user)
{
    int max_actions = config.value(MAX_ACTIONS);
    LimitResult limit = limiter.use(user.user_id, time(nullptr), max_actions, config.value(WINDOW_MINUTES));
    if (!limit.allowed)
    {
        long long minutes = (limit.resets_in_seconds + 59) / 60;
        send_json(res, 429, fail_json("You used all " + to_string(max_actions) + " actions, resets in " + to_string(minutes) + " min"));
        return false;
    }
    return true;
}

int read_small_number(const string &text)
{
    long long value = 0;
    if (!read_whole_number(text, value) || value > 1000)
    {
        return -1;
    }
    return (int)value;
}

bool read_case_input(const httplib::Request &req, httplib::Response &res, CaseInput &input)
{
    input.crime_type = req.get_param_value("crime_type");
    input.location = req.get_param_value("location");
    input.date = req.get_param_value("date");
    input.description = req.get_param_value("description");
    input.severity = read_small_number(req.get_param_value("severity"));
    input.priority = read_small_number(req.get_param_value("priority"));

    string problem = CaseService::check_input(input);
    if (problem != "")
    {
        send_json(res, 400, fail_json(problem));
        return false;
    }
    return true;
}

string input_text(const CaseInput &input)
{
    return input.crime_type + "\n" + input.location + "\n" + input.date + "\n" + input.description + "\n" +
           to_string(input.severity) + "\n" + to_string(input.priority);
}