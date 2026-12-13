#include "storage.h"
#include <iostream>
#include <fstream>
#include <cstdint>
using namespace std;

int main()
{
    const char *filename = "index_test.bin";
    remove(filename);
    bool first = Storage::append_index(1, 101, 1000, true, filename);
    bool second = Storage::append_index(2, 201, 2000, true, filename);
    bool third = Storage::append_index(1, 102, 3000, false, filename);

    if (!first || !second || !third)
    {
        cout << "Index append test failed." << endl;
        remove(filename);
        return 1;
    }

    ifstream file(filename, ios::binary);
    char magic[4];
    int version;
    file.read(magic, 4);
    file.read((char *)&version, sizeof(version));
    int ct = 0;
    int record_type;
    int record_id;
    long long file_pos;
    uint8_t active;
    while (file.read((char *)&record_type, sizeof(record_type)))
    {
        file.read((char *)&record_id, sizeof(record_id));
        file.read((char *)&file_pos, sizeof(file_pos));
        file.read((char *)&active, sizeof(active));
        if (!file.good())
        {
            cout << "Incomplete index entry." << endl;
            file.close();
            remove(filename);
            return 1;
        }
        ct++;
    }
    file.close();

    if (magic[0] != 'I' || magic[1] != 'N' ||
        magic[2] != 'D' || magic[3] != 'X' ||
        version != 1 || ct != 3)
    {
        cout << "Index verification failed." << endl;
        remove(filename);
        return 1;
    }
    cout << "Index header verified." << endl;
    cout << "Total index entries: " << ct << endl;
    cout << "Append-only index test passed!" << endl;
    remove(filename);
    return 0;
}