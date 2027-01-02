#include "server_http.h"
#include "httplib.h"
#include <cstdlib>
#include <iostream>
#include <sys/socket.h>
using namespace std;

httplib::TaskQueue *make_task_queue()
{
    return new httplib::ThreadPool(32);
}

void allow_reuse_address(socket_t sock)
{
    int yes = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (const void *)&yes, sizeof(yes));
}

int main(int argc, char **argv)
{
    int port = 8080;
    if (argc > 1)
    {
        port = atoi(argv[1]);
    }

    const char *origin_env = getenv("FRONTEND_ORIGIN");
    if (origin_env != nullptr)
    {
        allowed_origin = origin_env;
    }
    test_routes_on = getenv("ENABLE_TEST_ROUTES") != nullptr;

    if (!auth.load())
    {
        cout << "users.bin is damaged, refusing to start" << endl;
        return 1;
    }
    if (!config.load())
    {
        cout << "config.bin is damaged, refusing to start" << endl;
        return 1;
    }
    if (!history.load())
    {
        cout << "history.bin is damaged, refusing to start" << endl;
        return 1;
    }
    if (!archives.load())
    {
        cout << "archive.bin is damaged, refusing to start" << endl;
        return 1;
    }
    if (!cases.load())
    {
        cout << "cases.bin is damaged, refusing to start" << endl;
        return 1;
    }

    vector<HistoryEntry> past;
    history.between(0, 99999999999LL, history.count(), past);
    for (size_t i = 0; i < past.size(); i++)
    {
        if (past[i].action_type == ACTION_ADD && past[i].record_type == RECORD_CASE)
        {
            cases.remember_owner(past[i].record_id, past[i].user_id);
        }
    }

    worker = new RequestWorker(256, process_request);

    httplib::Server server;
    server.new_task_queue = make_task_queue;
    server.set_socket_options(allow_reuse_address);
    server.set_post_routing_handler(add_cors_headers);
    server.set_exception_handler(handle_error);

    server.Options(R"(/.*)", handle_options);
    server.Post("/signup", handle_signup);
    server.Post("/login", handle_login);
    server.Post("/logout", handle_logout);
    server.Get("/me", handle_me);
    server.Get("/investigations/history", handle_history);
    server.Get("/investigations/history/search", handle_history_search);
    server.Get("/cases", handle_list_cases);
    server.Post("/cases", handle_add_case);
    server.Get("/cases/urgent", handle_urgent_cases);
    server.Post("/cases/undo", handle_undo_case);
    server.Get(R"(/cases/(\d{1,9}))", handle_get_case);
    server.Put(R"(/cases/(\d{1,9}))", handle_update_case);
    server.Delete(R"(/cases/(\d{1,9}))", handle_delete_case);
    server.Post("/investigations/archive", handle_create_archive);
    server.Get("/investigations/archives", handle_list_archives);
    server.Get(R"(/investigations/archives/(\d{1,9}))", handle_get_archive);
    server.Get("/admin/config", handle_get_config);
    server.Put("/admin/config", handle_put_config);
    if (test_routes_on)
    {
        server.Post("/test/write", handle_test_write);
    }

    if (!server.bind_to_port("0.0.0.0", port))
    {
        cout << "Could not start on port " << port << ", is another server already running?" << endl;
        delete worker;
        return 1;
    }
    cout << "Server running on port " << port << " with " << auth.user_count() << " accounts" << endl;
    server.listen_after_bind();

    delete worker;
    return 0;
}