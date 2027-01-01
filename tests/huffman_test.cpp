#include "huffman.h"
#include <iostream>
using namespace std;

static bool round_trip(const string &text)
{
    vector<SymbolCount> table;
    string data;
    if (!Huffman::encode(text, table, data))
    {
        return false;
    }
    string back;
    if (!Huffman::decode(table, data, (int)text.size(), back))
    {
        return false;
    }
    return back == text;
}

int main()
{
    int failed = 0;

    if (!round_trip("") || !round_trip("a") || !round_trip("aaaaaaaaaaaa") || !round_trip("abracadabra") ||
        !round_trip("Account created: admin\nChanged settings: max_actions, locked\n"))
    {
        cout << "round trip failed" << endl;
        failed++;
    }

    string every_byte;
    for (int i = 0; i < 256; i++)
    {
        every_byte.push_back((char)i);
    }
    if (!round_trip(every_byte) || !round_trip(every_byte + every_byte + "zzz"))
    {
        cout << "every byte value failed" << endl;
        failed++;
    }

    string long_text;
    for (int i = 0; i < 3000; i++)
    {
        long_text = long_text + "#" + to_string(i) + " | admin | config | Changed settings: max_actions\n";
    }
    if (!round_trip(long_text))
    {
        cout << "long text failed" << endl;
        failed++;
    }

    vector<SymbolCount> table;
    string data;
    Huffman::encode("aaaabbc", table, data);
    if (table.size() != 3 || table[0].symbol != 'a' || table[0].count != 4 || data.size() != 2)
    {
        cout << "known small example failed" << endl;
        failed++;
    }

    Huffman::encode(long_text, table, data);
    if (data.size() * 10 >= long_text.size() * 6 || table.size() > 256)
    {
        cout << "compression failed" << endl;
        failed++;
    }

    vector<SymbolCount> table2;
    string data2;
    Huffman::encode(long_text, table2, data2);
    if (data != data2)
    {
        cout << "same input same output failed" << endl;
        failed++;
    }

    string back;
    string cut = data.substr(0, data.size() / 2);
    if (Huffman::decode(table, cut, (int)long_text.size(), back))
    {
        cout << "cut data accepted failed" << endl;
        failed++;
    }
    if (Huffman::decode(table, data, (int)long_text.size() + 1, back))
    {
        cout << "wrong size accepted failed" << endl;
        failed++;
    }
    vector<SymbolCount> bad = table;
    bad[0].symbol = 300;
    if (Huffman::decode(bad, data, (int)long_text.size(), back))
    {
        cout << "bad table accepted failed" << endl;
        failed++;
    }
    if (Huffman::decode(table, "", 5, back) || Huffman::decode(table, data, -1, back))
    {
        cout << "bad input accepted failed" << endl;
        failed++;
    }

    if (failed == 0)
    {
        cout << "all huffman tests passed" << endl;
    }
    return failed;
}
