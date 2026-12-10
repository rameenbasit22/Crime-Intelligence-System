#include "storage.h"
#include <fstream>
using namespace std;

bool Storage::save_cases(CrimeManager &manager, const char *filename)
{
    fstream file(filename, ios::out | ios::binary | ios::trunc);
    if (!file.is_open())
    {
        return false;
    }
    char magic[4] = {'C', 'R', 'I', 'M'};
    int version = 1;
    int ct = manager.get_case_ct();
    file.write(magic, 4);
    file.write((char *)&version, sizeof(version));
    file.write((char *)&ct, sizeof(ct));

    for (int i = 0; i < ct; i++)
    {
        CrimeCase crime = manager.get_case(i);
        file.write((char *)&crime.case_id, sizeof(crime.case_id));
        file.write(crime.crime_type, sizeof(crime.crime_type));
        file.write(crime.location, sizeof(crime.location));
        file.write(crime.date, sizeof(crime.date));
        file.write(crime.description, sizeof(crime.description));
        file.write((char *)&crime.severity, sizeof(crime.severity));
        file.write((char *)&crime.priority, sizeof(crime.priority));
        file.write((char *)&crime.active, sizeof(crime.active));
    }
    if (!file.good())
    {
        file.close();
        return false;
    }
    file.close();
    return true;
}
bool Storage::load_cases(CrimeManager &manager, const char *filename)
{
    fstream file(filename, ios::in | ios::binary);
    if (!file.is_open())
    {
        return false;
    }
    char magic[4];
    int version;
    int ct;
    file.read(magic, 4);
    file.read((char *)&version, sizeof(version));
    file.read((char *)&ct, sizeof(ct));
    if (magic[0] != 'C' || magic[1] != 'R' ||
        magic[2] != 'I' || magic[3] != 'M' ||
        version != 1 || ct < 0 || ct > 100000)
    {
        file.close();
        return false;
    }
    for (int i = 0; i < ct; i++)
    {
        CrimeCase crime{};
        file.read((char *)&crime.case_id, sizeof(crime.case_id));
        file.read(crime.crime_type, sizeof(crime.crime_type));
        file.read(crime.location, sizeof(crime.location));
        file.read(crime.date, sizeof(crime.date));
        file.read(crime.description, sizeof(crime.description));
        file.read((char *)&crime.severity, sizeof(crime.severity));
        file.read((char *)&crime.priority, sizeof(crime.priority));
        file.read((char *)&crime.active, sizeof(crime.active));
        if (!file.good())
        {
            file.close();
            return false;
        }
        if (!manager.add_case(crime))
        {
            file.close();
            return false;
        }
        if (crime.active == 0)
        {
            manager.delete_case(crime.case_id);
        }
    }
    file.close();
    return true;
}