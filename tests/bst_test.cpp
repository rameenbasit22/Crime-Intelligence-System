#include <iostream>
#include <cstring>
#include "bst.h"
using namespace std;

int main()
{
    BST tree;
    CrimeCase c1{};
    c1.case_id = 50;
    strcpy(c1.crime_type, "Robbery");

    CrimeCase c2{};
    c2.case_id = 30;
    strcpy(c2.crime_type, "Theft");

    CrimeCase c3{};
    c3.case_id = 70;
    strcpy(c3.crime_type, "Fraud");

    CrimeCase c4{};
    c4.case_id = 20;
    strcpy(c4.crime_type, "Assault");

    CrimeCase c5{};
    c5.case_id = 40;
    strcpy(c5.crime_type, "Burglary");

    cout << "Inserting crime cases..." << endl;
    tree.insert(c1);
    tree.insert(c2);
    tree.insert(c3);
    tree.insert(c4);
    tree.insert(c5);
    cout <<endl<< "Searching for case ID 40..." << endl;
    CrimeCase res = tree.search(40);
    if (res.case_id == 40)
    {
        cout << "Case found!" << endl;
        cout << "Case ID: " << res.case_id << endl;
        cout << "Crime Type: " << res.crime_type << endl;
    }
    else
    {
        cout << "Case not found!" << endl;
        return 1;
    }
    cout <<endl<< "Searching for case ID 100..." << endl;
    res = tree.search(100);
    if (res.case_id == 0)
    {
        cout << "Case not found. Correctly handled!" << endl;
    }
    else
    {
        cout << "Test failed!" << endl;
        return 1;
    }
    cout <<endl<< "All BST tests passed!" << endl;
    return 0;
}