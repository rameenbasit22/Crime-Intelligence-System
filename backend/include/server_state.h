#ifndef SERVER_STATE_H
#define SERVER_STATE_H
#include "action_limiter.h"
#include "archive_store.h"
#include "auth_service.h"
#include "case_service.h"
#include "config.h"
#include "history_log.h"
#include "merge_sort.h"
#include "request_worker.h"
#include "response_board.h"
#include "undo_stack.h"
#include "urgent_heap.h"
#include <string>
#include <vector>
using namespace std;

extern AuthService auth;
extern ConfigStore config;
extern HistoryLog history;
extern ArchiveStore archives;
extern CaseService cases;
extern UndoStack undo;
extern ActionLimiter limiter;
extern ResponseBoard board;
extern RequestWorker *worker;
extern string allowed_origin;
extern bool test_routes_on;

string json_escape(const string &text);
string fail_json(const string &message);
string role_name(int role);
string action_name(int action);
string record_name(int record);
vector<string> split_lines(const string &text);
string case_json(const CrimeCase &c);
void write_history(int user_id, int action, int record_type, int record_id, const string &summary);
string archive_json(const ArchiveInfo &info);
bool locked_now();
string history_entry_json(const HistoryEntry &e);
bool read_whole_number(const string &text, long long &value);
string entries_json(const vector<HistoryEntry> &entries);
void process_request(Request &job);
#endif