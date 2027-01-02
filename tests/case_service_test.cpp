#include "case_service.h"
#include "merge_sort.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
using namespace std;

static CaseInput make_input(const string &type, int severity, int priority, const string &date)
{
    CaseInput in;
    in.crime_type = type;
    in.location = "Lahore";
    in.date = date;
    in.description = "Test case";
    in.severity = severity;
    in.priority = priority;
    return in;
}

int main()
{
    int failed = 0;
    const char *file = "case_service_test.bin";
    const char *index = "case_service_test_index.bin";
    remove(file);
    remove(index);

    {
        CaseService service(file, index);
        if (!service.load() || service.active_count() != 0)
        {
            cout << "load without file failed" << endl;
            failed++;
        }

        CrimeCase a, b, c, before, after;
        if (service.add(make_input("Theft", 8, 3, "2026-03-10"), 1, a) != CASE_OK || a.case_id != 1 ||
            service.add(make_input("Fraud", 2, 9, "2026-01-05"), 2, b) != CASE_OK || b.case_id != 2 ||
            service.add(make_input("Assault", 5, 5, "2026-02-20"), 1, c) != CASE_OK || c.case_id != 3)
        {
            cout << "add failed" << endl;
            failed++;
        }

        CrimeCase found;
        if (!service.get(2, found) || string(found.crime_type) != "Fraud" || found.severity != 2 || service.get(99, found))
        {
            cout << "get failed" << endl;
            failed++;
        }

        vector<CrimeCase> out;
        service.list(SORT_BY_SEVERITY, 10, out);
        if (out.size() != 3 || out[0].case_id != 2 || out[1].case_id != 3 || out[2].case_id != 1)
        {
            cout << "sort by severity failed" << endl;
            failed++;
        }
        service.list(SORT_BY_DATE, 10, out);
        if (out.size() != 3 || out[0].case_id != 2 || out[1].case_id != 3 || out[2].case_id != 1)
        {
            cout << "sort by date failed" << endl;
            failed++;
        }
        service.list(SORT_BY_ID, 2, out);
        if (out.size() != 2 || out[0].case_id != 1 || out[1].case_id != 2)
        {
            cout << "sort by id with limit failed" << endl;
            failed++;
        }

        if (service.owner_of(1) != 1 || service.owner_of(2) != 2 || service.owner_of(77) != 0)
        {
            cout << "owners failed" << endl;
            failed++;
        }
        if (service.count_owned(1, 0, 0) != 2 || service.count_owned(1, 7, 0) != 1 || service.count_owned(1, 0, 1) != 1 ||
            service.count_owned(2, 0, 0) != 1 || service.count_owned(9, 0, 0) != 0)
        {
            cout << "count owned failed" << endl;
            failed++;
        }

        if (service.update(3, make_input("Robbery", 9, 9, "2026-02-21"), before, after) != CASE_OK ||
            string(before.crime_type) != "Assault" || string(after.crime_type) != "Robbery" || after.case_id != 3)
        {
            cout << "update failed" << endl;
            failed++;
        }
        service.get(3, found);
        if (string(found.crime_type) != "Robbery" || found.severity != 9)
        {
            cout << "update not visible failed" << endl;
            failed++;
        }
        if (service.update(99, make_input("X", 1, 1, "2026-01-01"), before, after) != CASE_NOT_FOUND)
        {
            cout << "update unknown failed" << endl;
            failed++;
        }

        if (service.restore(before) != CASE_OK)
        {
            cout << "restore failed" << endl;
            failed++;
        }
        service.get(3, found);
        if (string(found.crime_type) != "Assault" || found.severity != 5)
        {
            cout << "restore not visible failed" << endl;
            failed++;
        }

        if (service.remove(2, before) != CASE_OK || string(before.crime_type) != "Fraud" || service.get(2, found) ||
            service.active_count() != 2)
        {
            cout << "remove failed" << endl;
            failed++;
        }
        if (service.remove(2, before) != CASE_NOT_FOUND || service.restore(before) != CASE_NOT_FOUND)
        {
            cout << "remove twice failed" << endl;
            failed++;
        }

        service.list(SORT_BY_ID, 10, out);
        if (out.size() != 2 || out[0].case_id != 1 || out[1].case_id != 3)
        {
            cout << "list hides deleted failed" << endl;
            failed++;
        }

        CrimeCase d;
        if (service.add(make_input("Arson", 6, 6, "2026-03-01"), 2, d) != CASE_OK || d.case_id != 4)
        {
            cout << "id after delete failed" << endl;
            failed++;
        }

        service.urgent_candidates(6, out);
        if (out.size() != 2)
        {
            cout << "urgent candidates failed" << endl;
            failed++;
        }
    }

    {
        CaseService again(file, index);
        if (!again.load() || again.active_count() != 3)
        {
            cout << "reload after restart failed" << endl;
            failed++;
        }
        CrimeCase found, e;
        if (!again.get(4, found) || string(found.crime_type) != "Arson" || again.get(2, found))
        {
            cout << "reloaded data failed" << endl;
            failed++;
        }
        if (again.add(make_input("Vandalism", 1, 1, "2026-03-02"), 1, e) != CASE_OK || e.case_id != 5)
        {
            cout << "ids continue after restart failed" << endl;
            failed++;
        }
        again.remember_owner(5, 3);
        if (again.owner_of(5) != 3)
        {
            cout << "remember owner failed" << endl;
            failed++;
        }
    }

    ifstream index_check(index, ios::binary);
    char magic[4];
    index_check.read(magic, 4);
    if (!index_check.good() || string(magic, 4) != "INDX")
    {
        cout << "index file failed" << endl;
        failed++;
    }
    index_check.close();

    CaseInput ok = make_input("Theft", 5, 5, "2026-03-10");
    if (CaseService::check_input(ok) != "")
    {
        cout << "valid input rejected failed" << endl;
        failed++;
    }
    CaseInput bad = ok;
    bad.crime_type = "";
    CaseInput bad2 = ok;
    bad2.location = string(64, 'x');
    CaseInput bad3 = ok;
    bad3.description = "two\nlines";
    CaseInput bad4 = ok;
    bad4.date = "10-03-2026";
    CaseInput bad5 = ok;
    bad5.date = "2026-13-01";
    CaseInput bad6 = ok;
    bad6.severity = 0;
    CaseInput bad7 = ok;
    bad7.priority = 11;
    CaseInput bad8 = ok;
    bad8.description = "";
    if (CaseService::check_input(bad) == "" || CaseService::check_input(bad2) == "" || CaseService::check_input(bad3) == "" ||
        CaseService::check_input(bad4) == "" || CaseService::check_input(bad5) == "" || CaseService::check_input(bad6) == "" ||
        CaseService::check_input(bad7) == "" || CaseService::check_input(bad8) == "")
    {
        cout << "bad input accepted failed" << endl;
        failed++;
    }

    {
        ofstream broken(file, ios::binary | ios::trunc);
        broken << "NOPE and some garbage";
    }
    {
        CaseService damaged(file, index);
        if (damaged.load())
        {
            cout << "damaged file accepted failed" << endl;
            failed++;
        }
    }

    remove(file);
    remove(index);
    if (failed == 0)
    {
        cout << "all case service tests passed" << endl;
    }
    return failed;
}