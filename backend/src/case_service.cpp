#include "case_service.h"
#include "storage.h"
#include <cstring>
#include <fstream>
using namespace std;

static const int CASE_RECORD_SIZE = 381;
static const int CASE_HEADER_SIZE = 12;

static bool has_control_character(const string &text)
{
    for (size_t i = 0; i < text.size(); i++)
    {
        if ((unsigned char)text[i] < 32)
        {
            return true;
        }
    }
    return false;
}

static bool valid_date(const string &date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
    {
        return false;
    }
    for (int i = 0; i < 10; i++)
    {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
        {
            return false;
        }
    }
    int month = (date[5] - '0') * 10 + (date[6] - '0');
    int day = (date[8] - '0') * 10 + (date[9] - '0');
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

CaseService::CaseService(const string &cases_file, const string &index_file_name)
{
    file = cases_file;
    index_file = index_file_name;
    next_id = 1;
}

bool CaseService::load()
{
    unique_lock<mutex> guard(lock);

    ifstream probe(file, ios::binary);
    if (!probe.is_open())
    {
        return true;
    }
    probe.close();

    if (!Storage::load_cases(manager, file.c_str()))
    {
        return false;
    }
    for (int i = 0; i < manager.get_case_ct(); i++)
    {
        int id = manager.get_case(i).case_id;
        if (id >= next_id)
        {
            next_id = id + 1;
        }
    }
    return true;
}

string CaseService::check_input(const CaseInput &input)
{
    if (input.crime_type.empty() || input.crime_type.size() > 31)
    {
        return "crime_type must be 1 to 31 characters";
    }
    if (input.location.empty() || input.location.size() > 63)
    {
        return "location must be 1 to 63 characters";
    }
    if (input.description.empty() || input.description.size() > 255)
    {
        return "description must be 1 to 255 characters";
    }
    if (has_control_character(input.crime_type) || has_control_character(input.location) ||
        has_control_character(input.description))
    {
        return "Text fields cannot contain line breaks or control characters";
    }
    if (!valid_date(input.date))
    {
        return "date must look like 2026-03-15";
    }
    if (input.severity < 1 || input.severity > 10)
    {
        return "severity must be a number from 1 to 10";
    }
    if (input.priority < 1 || input.priority > 10)
    {
        return "priority must be a number from 1 to 10";
    }
    return "";
}

int CaseService::find_index(int case_id)
{
    for (int i = 0; i < manager.get_case_ct(); i++)
    {
        if (manager.get_case(i).case_id == case_id)
        {
            return i;
        }
    }
    return -1;
}

int CaseService::owner_unlocked(int case_id)
{
    int owner = 0;
    if (owners.find(to_string(case_id), owner))
    {
        return owner;
    }
    return 0;
}

bool CaseService::save(int case_id)
{
    if (!Storage::save_cases(manager, file.c_str()))
    {
        return false;
    }
    int index = find_index(case_id);
    if (index >= 0)
    {
        long long position = CASE_HEADER_SIZE + (long long)index * CASE_RECORD_SIZE;
        Storage::append_index(1, case_id, position, manager.get_case(index).active == 1, index_file.c_str());
    }
    return true;
}

static CrimeCase make_case(int case_id, const CaseInput &input)
{
    CrimeCase c;
    memset(&c, 0, sizeof(c));
    c.case_id = case_id;
    strncpy(c.crime_type, input.crime_type.c_str(), sizeof(c.crime_type) - 1);
    strncpy(c.location, input.location.c_str(), sizeof(c.location) - 1);
    strncpy(c.date, input.date.c_str(), sizeof(c.date) - 1);
    strncpy(c.description, input.description.c_str(), sizeof(c.description) - 1);
    c.severity = input.severity;
    c.priority = input.priority;
    c.active = 1;
    return c;
}

int CaseService::add(const CaseInput &input, int user_id, CrimeCase &created)
{
    unique_lock<mutex> guard(lock);
    CrimeCase c = make_case(next_id, input);
    if (!manager.add_case(c))
    {
        return CASE_SAVE_FAILED;
    }
    if (!save(c.case_id))
    {
        manager.delete_case(c.case_id);
        return CASE_SAVE_FAILED;
    }
    owners.insert(to_string(c.case_id), user_id);
    next_id++;
    created = c;
    return CASE_OK;
}

int CaseService::update(int case_id, const CaseInput &input, CrimeCase &before, CrimeCase &after)
{
    unique_lock<mutex> guard(lock);
    int index = find_index(case_id);
    if (index < 0 || manager.get_case(index).active == 0)
    {
        return CASE_NOT_FOUND;
    }

    before = manager.get_case(index);
    after = make_case(case_id, input);
    manager.update_case(case_id, after);
    if (!save(case_id))
    {
        manager.update_case(case_id, before);
        return CASE_SAVE_FAILED;
    }
    return CASE_OK;
}

int CaseService::remove(int case_id, CrimeCase &before)
{
    unique_lock<mutex> guard(lock);
    int index = find_index(case_id);
    if (index < 0 || manager.get_case(index).active == 0)
    {
        return CASE_NOT_FOUND;
    }

    before = manager.get_case(index);
    manager.delete_case(case_id);
    if (!save(case_id))
    {
        return CASE_SAVE_FAILED;
    }
    return CASE_OK;
}

int CaseService::restore(const CrimeCase &old_values)
{
    unique_lock<mutex> guard(lock);
    int index = find_index(old_values.case_id);
    if (index < 0 || manager.get_case(index).active == 0)
    {
        return CASE_NOT_FOUND;
    }

    CrimeCase current = manager.get_case(index);
    manager.update_case(old_values.case_id, old_values);
    if (!save(old_values.case_id))
    {
        manager.update_case(old_values.case_id, current);
        return CASE_SAVE_FAILED;
    }
    return CASE_OK;
}

bool CaseService::get(int case_id, CrimeCase &out)
{
    unique_lock<mutex> guard(lock);
    CrimeCase found = manager.search_case(case_id);
    if (found.case_id == 0)
    {
        return false;
    }
    out = found;
    return true;
}

void CaseService::list(int sort_option, int limit, vector<CrimeCase> &out)
{
    unique_lock<mutex> guard(lock);
    manager.sort_cases(sort_option);
    out.clear();
    for (int i = 0; i < manager.get_case_ct() && (int)out.size() < limit; i++)
    {
        CrimeCase c = manager.get_case(i);
        if (c.active == 1)
        {
            out.push_back(c);
        }
    }
}

void CaseService::urgent_candidates(int min_severity, vector<CrimeCase> &out)
{
    unique_lock<mutex> guard(lock);
    out.clear();
    for (int i = 0; i < manager.get_case_ct(); i++)
    {
        CrimeCase c = manager.get_case(i);
        if (c.active == 1 && c.severity >= min_severity)
        {
            out.push_back(c);
        }
    }
}

void CaseService::remember_owner(int case_id, int user_id)
{
    unique_lock<mutex> guard(lock);
    owners.insert(to_string(case_id), user_id);
}

int CaseService::owner_of(int case_id)
{
    unique_lock<mutex> guard(lock);
    return owner_unlocked(case_id);
}

int CaseService::count_owned(int user_id, int min_severity, int skip_case_id)
{
    unique_lock<mutex> guard(lock);
    int total = 0;
    for (int i = 0; i < manager.get_case_ct(); i++)
    {
        CrimeCase c = manager.get_case(i);
        if (c.active == 1 && c.severity >= min_severity && c.case_id != skip_case_id &&
            owner_unlocked(c.case_id) == user_id)
        {
            total++;
        }
    }
    return total;
}

int CaseService::active_count()
{
    unique_lock<mutex> guard(lock);
    return manager.get_active_case_ct();
}