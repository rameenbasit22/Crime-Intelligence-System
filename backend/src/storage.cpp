#include "storage.h"
#include <fstream>
#include <cstdint>
#include <cstring>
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
    if (!file.good() ||
        magic[0] != 'C' || magic[1] != 'R' ||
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

        if (!file.good() || !manager.add_case(crime))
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
bool Storage::save_suspects(SuspectManager &manager, const char *filename)
{
    fstream file(filename, ios::out | ios::binary | ios::trunc);
    if (!file.is_open())
      {
          return false;
      }
    char magic[4] = {'S', 'U', 'S', 'C'};
    int version = 1;
    int ct = manager.get_suspect_ct();
    file.write(magic, 4);
    file.write((char *)&version, sizeof(version));
    file.write((char *)&ct, sizeof(ct));
    for (int i = 0; i < ct; i++)
    {
        Suspect suspect = manager.get_suspect(i);
        file.write((char *)&suspect.suspect_id, sizeof(suspect.suspect_id));
        file.write(suspect.name, sizeof(suspect.name));
        file.write(suspect.age, sizeof(suspect.age));
        file.write(suspect.gender, sizeof(suspect.gender));
        file.write(suspect.address, sizeof(suspect.address));
        file.write(suspect.description, sizeof(suspect.description));
        file.write((char *)&suspect.active, sizeof(suspect.active));
    }
    if (!file.good())
    {
        file.close();
        return false;
    }
    file.close();
    return true;
}
bool Storage::load_suspects(SuspectManager &manager, const char *filename)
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
    if (!file.good() ||
        magic[0] != 'S' || magic[1] != 'U' ||
        magic[2] != 'S' || magic[3] != 'C' ||
        version != 1 || ct < 0 || ct > 100000)
    {
        file.close();
        return false;
    }
    for (int i = 0; i < ct; i++)
    {
        Suspect suspect{};
        file.read((char *)&suspect.suspect_id, sizeof(suspect.suspect_id));
        file.read(suspect.name, sizeof(suspect.name));
        file.read(suspect.age, sizeof(suspect.age));
        file.read(suspect.gender, sizeof(suspect.gender));
        file.read(suspect.address, sizeof(suspect.address));
        file.read(suspect.description, sizeof(suspect.description));
        file.read((char *)&suspect.active, sizeof(suspect.active));
        if (!file.good() || !manager.add_suspect(suspect))
        {
            file.close();
            return false;
        }
        if (suspect.active == 0)
          {
              manager.delete_suspect(suspect.suspect_id);
          }
    }
    file.close();
    return true;
}
bool Storage::save_evidence(EvidenceManager &manager, const char *filename)
{
    fstream file(filename, ios::out | ios::binary | ios::trunc);
    if (!file.is_open())
     {
           return false;
     }
    char magic[4] = {'E', 'V', 'I', 'D'};
    int version = 1;
    int ct = manager.get_evidence_ct();
    file.write(magic, 4);
    file.write((char *)&version, sizeof(version));
    file.write((char *)&ct, sizeof(ct));
    for (int i = 0; i < ct; i++)
    {
        Evidence item = manager.get_evidence(i);
        file.write((char *)&item.evidence_id, sizeof(item.evidence_id));
        file.write((char *)&item.case_id, sizeof(item.case_id));
        file.write(item.evidence_type, sizeof(item.evidence_type));
        file.write(item.description, sizeof(item.description));
        file.write(item.date, sizeof(item.date));
        file.write((char *)&item.active, sizeof(item.active));
    }
    if (!file.good())
    {
        file.close();
        return false;
    }
    file.close();
    return true;
}
bool Storage::load_evidence(EvidenceManager &manager, const char *filename)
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
    if (!file.good() ||
        magic[0] != 'E' || magic[1] != 'V' ||
        magic[2] != 'I' || magic[3] != 'D' ||
        version != 1 || ct < 0 || ct > 100000)
    {
        file.close();
        return false;
    }
    for (int i = 0; i < ct; i++)
    {
        Evidence item{};
        file.read((char *)&item.evidence_id, sizeof(item.evidence_id));
        file.read((char *)&item.case_id, sizeof(item.case_id));
        file.read(item.evidence_type, sizeof(item.evidence_type));
        file.read(item.description, sizeof(item.description));
        file.read(item.date, sizeof(item.date));
        file.read((char *)&item.active, sizeof(item.active));
        if (!file.good() || !manager.add_evidence(item))
        {
            file.close();
            return false;
        }
        if (item.active == 0)
         {
               manager.delete_evidence(item.evidence_id);
         }
    }
    file.close();
    return true;
}

bool Storage::save_relationships(RelationshipManager &manager, const char *filename)
{
    fstream file(filename, ios::out | ios::binary | ios::trunc);
    if (!file.is_open())
    {
        return false;
    }
    char magic[4] = {'R', 'E', 'L', 'A'};
    int version = 2;
    int ct = manager.get_edge_ct();
    file.write(magic, 4);
    file.write((char *)&version, sizeof(version));
    file.write((char *)&ct, sizeof(ct));

    for (int i = 0; i < ct; i++)
    {
        int type1 = manager.get_edge_type1(i);
        int id1 = manager.get_edge_id1(i);
        int type2 = manager.get_edge_type2(i);
        int id2 = manager.get_edge_id2(i);

        file.write((char *)&type1, sizeof(type1));
        file.write((char *)&id1, sizeof(id1));
        file.write((char *)&type2, sizeof(type2));
        file.write((char *)&id2, sizeof(id2));
    }
    if (!file.good())
    {
        file.close();
        return false;
    }
    file.close();
    return true;
}
bool Storage::load_relationships(
    RelationshipManager &manager,
    CrimeManager &crime_manager,
    SuspectManager &suspect_manager,
    EvidenceManager &evidence_manager,
    const char *filename
)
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

    if (!file.good() ||
        magic[0] != 'R' || magic[1] != 'E' ||
        magic[2] != 'L' || magic[3] != 'A' ||
        (version != 1 && version != 2) ||
        ct < 0 || ct > 200)
    {
        file.close();
        return false;
    }
    for (int i = 0; i < ct; i++)
    {
        int type1 = SUSPECT_NODE;
        int id1;
        int type2 = SUSPECT_NODE;
        int id2;

        if (version == 1)
        {
            file.read((char *)&id1, sizeof(id1));
            file.read((char *)&id2, sizeof(id2));
        }
        else
        {
            file.read((char *)&type1, sizeof(type1));
            file.read((char *)&id1, sizeof(id1));
            file.read((char *)&type2, sizeof(type2));
            file.read((char *)&id2, sizeof(id2));
        }

        if (!file.good() ||
            type1 < SUSPECT_NODE || type1 > EVIDENCE_NODE ||
            type2 < SUSPECT_NODE || type2 > EVIDENCE_NODE ||
            id1 <= 0 || id2 <= 0 ||
            (type1 == type2 && id1 == id2))
        {
            file.close();
            return false;
        }

        bool first_exists = false;
        bool second_exists = false;

if (type1 == SUSPECT_NODE)
{
    first_exists = suspect_manager.search_suspect(id1).suspect_id != 0;
}
else if (type1 == CASE_NODE)
{
    first_exists = crime_manager.search_case(id1).case_id != 0;
}
else if (type1 == EVIDENCE_NODE)
{
    first_exists = evidence_manager.search_evidence(id1).evidence_id != 0;
}

if (type2 == SUSPECT_NODE)
{
    second_exists = suspect_manager.search_suspect(id2).suspect_id != 0;
}
else if (type2 == CASE_NODE)
{
    second_exists = crime_manager.search_case(id2).case_id != 0;
}
else if (type2 == EVIDENCE_NODE)
{
    second_exists = evidence_manager.search_evidence(id2).evidence_id != 0;
}
if (first_exists && second_exists)
{
    manager.add_relationship(
        (NodeType)type1,
        id1,
        (NodeType)type2,
        id2
    );
}
    }
    file.close();
    return true;
}
bool Storage::append_index(int record_type, int record_id,long long file_position, bool active,
    const char *filename)
{
    fstream file(filename, ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        ofstream file1(filename, ios::out | ios::binary);
        if (!file1.is_open())
        {
            return false;
        }
        char magic[4] = {'I', 'N', 'D', 'X'};
        int version = 1;
        file1.write(magic, 4);
        file1.write((char *)&version, sizeof(version));

        if (!file1.good())
        {
            file1.close();
            return false;
        }
        file1.close();

        file.open(filename, ios::in | ios::out | ios::binary);
        if (!file.is_open())
        {
            return false;
        }
    }

    char magic[4];
    int version;
    file.read(magic, 4);
    file.read((char *)&version, sizeof(version));
    if (!file.good() ||
        magic[0] != 'I' || magic[1] != 'N' ||
        magic[2] != 'D' || magic[3] != 'X' ||
        version != 1)
    {
        file.close();
        return false;
    }
    file.clear();
    file.seekp(0, ios::end);
    uint8_t active_status = active ? 1 : 0;

    file.write((char *)&record_type, sizeof(record_type));
    file.write((char *)&record_id, sizeof(record_id));
    file.write((char *)&file_position, sizeof(file_position));
    file.write((char *)&active_status, sizeof(active_status));

    if (!file.good())
    {
        file.close();
        return false;
    }
    file.close();
    return true;
}