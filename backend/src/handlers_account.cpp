#include "server_http.h"
#include "httplib.h"
#include <ctime>
using namespace std;

void handle_signup(const httplib::Request &req, httplib::Response &res)
{
    if (locked_now())
    {
        send_json(res, 423, fail_json("The system is locked for maintenance, please try again later"));
        return;
    }

    string username = req.get_param_value("username");
    string password = req.get_param_value("password");

    string problem = AuthService::check_credentials(username, password);
    if (problem != "")
    {
        send_json(res, 400, fail_json(problem));
        return;
    }

    Request job;
    job.id = board.new_ticket();
    job.user_id = 0;
    job.action = "signup";
    job.body = username + "\n" + password;
    run_job(res, job);
}

void handle_login(const httplib::Request &req, httplib::Response &res)
{
    string username = req.get_param_value("username");
    string password = req.get_param_value("password");

    AuthResult result = auth.login(username, password);
    if (!result.ok)
    {
        send_json(res, result.status, fail_json(result.message));
        return;
    }
    send_json(res, 200, "{\"ok\":true,\"token\":\"" + result.token + "\",\"user_id\":" + to_string(result.user_id) + ",\"role\":\"" + role_name(result.role) + "\"}");
}

void handle_logout(const httplib::Request &req, httplib::Response &res)
{
    string token = token_from(req);
    if (token == "" || !auth.logout(token))
    {
        send_json(res, 401, fail_json("You are not logged in"));
        return;
    }
    send_json(res, 200, "{\"ok\":true}");
}

void handle_me(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_user(req, res, user))
    {
        return;
    }
    send_json(res, 200, "{\"ok\":true,\"user_id\":" + to_string(user.user_id) + ",\"username\":\"" + json_escape(user.username) + "\",\"role\":\"" + role_name(user.role) + "\"}");
}

void handle_get_config(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_admin(req, res, user))
    {
        return;
    }
    send_json(res, 200, "{\"ok\":true,\"config\":" + ConfigStore::to_json(config.get()) + "}");
}

void handle_put_config(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_admin(req, res, user))
    {
        return;
    }

    string body;
    for (httplib::Params::const_iterator it = req.params.begin(); it != req.params.end(); ++it)
    {
        if (it->first.find('\n') != string::npos || it->second.find('\n') != string::npos)
        {
            send_json(res, 400, fail_json("Settings contain an invalid character"));
            return;
        }
        body = body + it->first + "=" + it->second + "\n";
    }

    Request job;
    job.id = board.new_ticket();
    job.user_id = user.user_id;
    job.action = "update_config";
    job.body = body;
    run_job(res, job);
}

void handle_test_write(const httplib::Request &req, httplib::Response &res)
{
    User user;
    if (!require_user(req, res, user))
    {
        return;
    }
    if (locked_now())
    {
        send_json(res, 423, fail_json("The system is locked for maintenance, no changes are allowed right now"));
        return;
    }

    int max_actions = config.value(MAX_ACTIONS);
    LimitResult limit = limiter.use(user.user_id, time(nullptr), max_actions, config.value(WINDOW_MINUTES));
    if (!limit.allowed)
    {
        long long minutes = (limit.resets_in_seconds + 59) / 60;
        send_json(res, 429, fail_json("You used all " + to_string(max_actions) + " actions, resets in " + to_string(minutes) + " min"));
        return;
    }

    Request job;
    job.id = board.new_ticket();
    job.user_id = user.user_id;
    job.action = "test_write";
    job.body = to_string(limit.remaining);
    run_job(res, job);
}

void handle_options(const httplib::Request &, httplib::Response &res)
{
    res.status = 204;
}

void add_cors_headers(const httplib::Request &, httplib::Response &res)
{
    res.set_header("Access-Control-Allow-Origin", allowed_origin);
    res.set_header("Access-Control-Allow-Headers", "Authorization, Content-Type");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
}

void handle_error(const httplib::Request &, httplib::Response &res, exception_ptr)
{
    send_json(res, 500, fail_json("Something went wrong on the server"));
}