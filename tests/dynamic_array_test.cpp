#include <iostream>
#include <cstring>
#include "dynamic_array.h"
using namespace std;
int main()
{
    DynamicArray crimes;
    CrimeCase c1{};
    c1.case_id = 101;
    strcpy(c1.crime_type, "Robbery");
    c1.severity = 8;

    CrimeCase c2{};
    c2.case_id = 102;
    strcpy(c2.crime_type, "Theft");
    c2.severity = 5;

    CrimeCase c3{};
    c3.case_id = 103;
    strcpy(c3.crime_type, "Fraud");
    c3.severity = 7;

    cout << "Adding crime cases..." << endl;
    crimes.add(c1);
    crimes.add(c2);
    crimes.add(c3);

    cout << "Total cases: " << crimes.get_size() << endl;
    cout <<endl<< "Displaying crime cases:" << endl;
    for (int i = 0; i < crimes.get_size(); i++)
    {
        CrimeCase temp = crimes.get(i);
        cout << "Case ID: " << temp.case_id << endl;
        cout << "Crime Type: " << temp.crime_type << endl;
        cout << "Severity: " << temp.severity << endl;
        cout << "-------------------" << endl;
    }
    cout <<endl<< "Testing invalid index..." << endl;
    CrimeCase invalid = crimes.get(10);
    if (invalid.case_id == 0)
    {
        cout << "Invalid index handled correctly." << endl;
    }
    cout <<endl<< "Dynamic Array test completed!" << endl;
    return 0;
}