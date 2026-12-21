#include "file_header.h"
#include <cstdio>
#include <iostream>
using namespace std;

int main()
{
    ofstream out("header_test.bin", ios::binary);
    write_header(out, "USER", 1, 5);
    out.close();

    ifstream in("header_test.bin", ios::binary);
    int32_t count = 0;
    if (read_header(in, "USER", 1, count) && count == 5)
    {
        cout << "header test passed" << endl;
    }
    else
    {
        cout << "header test failed" << endl;
    }
    in.close();

    ifstream bad("header_test.bin", ios::binary);
    if (read_header(bad, "HIST", 1, count))
    {
        cout << "wrong magic test failed" << endl;
    }
    else
    {
        cout << "wrong magic test passed" << endl;
    }
    remove("header_test.bin");
    return 0;
}
