#include "archive_store.h"
#include <cstdio>
#include <fstream>
#include <iostream>
using namespace std;

static long file_size(const char *name)
{
    ifstream in(name, ios::binary | ios::ate);
    if (!in.is_open())
    {
        return -1;
    }
    return (long)in.tellg();
}

static string make_report(int lines, const string &word)
{
    string report = "Report\n";
    for (int i = 0; i < lines; i++)
    {
        report = report + "#" + to_string(i) + " | " + word + " | config | Changed settings\n";
    }
    return report;
}

int main()
{
    int failed = 0;
    const char *file = "archive_test.bin";
    remove(file);

    string first = make_report(5, "admin");
    string second = make_report(400, "rameen");
    string third = "x";

    {
        ArchiveStore store(file);
        ArchiveInfo info;
        if (!store.load() || store.count() != 0)
        {
            cout << "load without file failed" << endl;
            failed++;
        }

        if (store.create("", 1, 100, info))
        {
            cout << "empty text accepted failed" << endl;
            failed++;
        }

        if (!store.create(first, 1, 100, info) || info.archive_id != 1 || info.original_size != (int)first.size())
        {
            cout << "create first failed" << endl;
            failed++;
        }
        if (!store.create(second, 2, 200, info) || info.archive_id != 2 || info.created_by != 2)
        {
            cout << "create second failed" << endl;
            failed++;
        }
        if (info.stored_size >= info.original_size)
        {
            cout << "big archive not smaller failed" << endl;
            failed++;
        }
        if (!store.create(third, 1, 300, info) || info.archive_id != 3)
        {
            cout << "create single character failed" << endl;
            failed++;
        }

        string back;
        if (!store.read(2, back) || back != second || !store.read(1, back) || back != first || !store.read(3, back) || back != third)
        {
            cout << "read back failed" << endl;
            failed++;
        }
        if (store.read(0, back) || store.read(4, back) || store.read(-1, back))
        {
            cout << "unknown id accepted failed" << endl;
            failed++;
        }

        vector<ArchiveInfo> infos;
        store.list(infos);
        long total = 12;
        for (size_t i = 0; i < infos.size(); i++)
        {
            total = total + infos[i].stored_size;
        }
        if (infos.size() != 3 || file_size(file) != total || infos[1].offset != infos[0].offset + infos[0].stored_size)
        {
            cout << "file layout failed" << endl;
            failed++;
        }
    }

    {
        ArchiveStore again(file);
        if (!again.load() || again.count() != 3)
        {
            cout << "reload after restart failed" << endl;
            failed++;
        }
        string back;
        if (!again.read(2, back) || back != second)
        {
            cout << "read after restart failed" << endl;
            failed++;
        }
        ArchiveInfo info;
        if (!again.create(first, 3, 400, info) || info.archive_id != 4 || !again.read(4, back) || back != first)
        {
            cout << "ids continue after restart failed" << endl;
            failed++;
        }
    }

    {
        ofstream broken(file, ios::binary | ios::trunc);
        broken << "NOPE and garbage that is long enough to look like a header";
    }
    {
        long size_before = file_size(file);
        ArchiveStore damaged(file);
        ArchiveInfo info;
        if (damaged.load() || damaged.create(first, 1, 500, info))
        {
            cout << "damaged file accepted failed" << endl;
            failed++;
        }
        ifstream check(file, ios::binary);
        char start[4];
        check.read(start, 4);
        if (file_size(file) != size_before || string(start, 4) != "NOPE")
        {
            cout << "damaged file was overwritten failed" << endl;
            failed++;
        }
    }

    remove(file);
    {
        ArchiveStore store(file);
        ArchiveInfo info;
        store.load();
        store.create(second, 1, 100, info);
    }
    {
        ifstream whole(file, ios::binary);
        string bytes((istreambuf_iterator<char>(whole)), istreambuf_iterator<char>());
        whole.close();
        ofstream cut(file, ios::binary | ios::trunc);
        cut.write(bytes.data(), bytes.size() / 2);
    }
    {
        ArchiveStore truncated(file);
        if (truncated.load())
        {
            cout << "truncated file accepted failed" << endl;
            failed++;
        }
    }

    remove(file);
    if (failed == 0)
    {
        cout << "all archive store tests passed" << endl;
    }
    return failed;
}