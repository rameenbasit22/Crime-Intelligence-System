#ifndef SERVER_HTTP_H
#define SERVER_HTTP_H
#include "server_state.h"

namespace httplib
{
struct Request;
struct Response;
}

string token_from(const httplib::Request &req);
void send_json(httplib::Response &res, int status, const string &body);
void run_job(httplib::Response &res, const Request &job);
bool require_user(const httplib::Request &req, httplib::Response &res, User &user);
bool require_admin(const httplib::Request &req, httplib::Response &res, User &user);
bool read_limit(const httplib::Request &req, httplib::Response &res, int &limit);
bool begin_write(const httplib::Request &req, httplib::Response &res, User &user);
bool spend_action(httplib::Response &res, const User &user);
int read_small_number(const string &text);
bool read_case_input(const httplib::Request &req, httplib::Response &res, CaseInput &input);
string input_text(const CaseInput &input);

void handle_signup(const httplib::Request &req, httplib::Response &res);
void handle_login(const httplib::Request &req, httplib::Response &res);
void handle_logout(const httplib::Request &req, httplib::Response &res);
void handle_me(const httplib::Request &req, httplib::Response &res);
void handle_history(const httplib::Request &req, httplib::Response &res);
void handle_history_search(const httplib::Request &req, httplib::Response &res);
void handle_add_case(const httplib::Request &req, httplib::Response &res);
void handle_update_case(const httplib::Request &req, httplib::Response &res);
void handle_delete_case(const httplib::Request &req, httplib::Response &res);
void handle_undo_case(const httplib::Request &req, httplib::Response &res);
void handle_get_case(const httplib::Request &req, httplib::Response &res);
void handle_list_cases(const httplib::Request &req, httplib::Response &res);
void handle_urgent_cases(const httplib::Request &req, httplib::Response &res);
void handle_create_archive(const httplib::Request &req, httplib::Response &res);
void handle_list_archives(const httplib::Request &req, httplib::Response &res);
void handle_get_archive(const httplib::Request &req, httplib::Response &res);
void handle_get_config(const httplib::Request &req, httplib::Response &res);
void handle_put_config(const httplib::Request &req, httplib::Response &res);
void handle_test_write(const httplib::Request &req, httplib::Response &res);
void handle_options(const httplib::Request &, httplib::Response &res);
void add_cors_headers(const httplib::Request &, httplib::Response &res);
void handle_error(const httplib::Request &, httplib::Response &res, exception_ptr);
#endif