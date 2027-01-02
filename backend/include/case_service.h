#ifndef CASE_SERVICE_H
#define CASE_SERVICE_H
#include "crime_manager.h"
#include "hash_table.h"
#include <mutex>
#include <string>
#include <vector>
using namespace std;

struct CaseInput
{
    string crime_type;
    string location;
    string date;
    string description;
    int severity;
    int priority;
};

enum CaseResult
{
    CASE_OK = 0,
    CASE_NOT_FOUND = 1,
    CASE_SAVE_FAILED = 2
};

class CaseService
{
public:
    CaseService(const string &cases_file, const string &index_file_name);

    bool load();
    static string check_input(const CaseInput &input);
    int add(const CaseInput &input, int user_id, CrimeCase &created);
    int update(int case_id, const CaseInput &input, CrimeCase &before, CrimeCase &after);
    int remove(int case_id, CrimeCase &before);
    int restore(const CrimeCase &old_values);
    bool get(int case_id, CrimeCase &out);
    void list(int sort_option, int limit, vector<CrimeCase> &out);
    void urgent_candidates(int min_severity, vector<CrimeCase> &out);
    void remember_owner(int case_id, int user_id);
    int owner_of(int case_id);
    int count_owned(int user_id, int min_severity, int skip_case_id);
    int active_count();

private:
    CrimeManager manager;
    HashTable owners;
    string file;
    string index_file;
    int next_id;
    mutex lock;

    int find_index(int case_id);
    int owner_unlocked(int case_id);
    bool save(int case_id);
};
#endif