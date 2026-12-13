#include "dashboard.h"
#include <fstream>
#include <string>
using namespace std;

void write_string(ofstream &file, const char *value)
{
    file << "\"";
    for (int i = 0; value[i] != '\0'; i++)
    {
        if (value[i] == '"' || value[i] == '\\')
        {
            file << '\\' << value[i];
        }
        else if (value[i] == '\n')
        {
            file << "\\n";
        }
        else if (value[i] == '\r')
        {
            file << "\\r";
        }
        else if (value[i] == '\t')
        {
            file << "\\t";
        }
        else
        {
            file << value[i];
        }
    }
    file << "\"";
}
void export_dashboard_data(
    CrimeManager &crime_manager,
    SuspectManager &suspect_manager,
    EvidenceManager &evidence_manager,
    RelationshipManager &relationship_manager
)
{
    ofstream file("frontend/dashboard-data.js");
    if (!file)
    {
        return;
    }
    file << "window.dashboardData = {\n";
    file << "totalCases: " << crime_manager.get_case_ct() << ",\n";
    file << "activeCases: " << crime_manager.get_active_case_ct() << ",\n";
    file << "totalSuspects: " << suspect_manager.get_active_suspect_ct() << ",\n";
    file << "totalEvidence: " << evidence_manager.get_active_evidence_ct() << ",\n";
    file << "cases: [\n";

    bool first = true;
    for (int i = 0; i < crime_manager.get_case_ct(); i++)
    {
        CrimeCase item = crime_manager.get_case(i);
        if (item.active != 1)
            {
                continue;
            }
        if (!first)
            {
                file << ",\n";
            }
        first = false;
        file << "{id:" << item.case_id << ", type:";
        write_string(file, item.crime_type);
        file << ", location:";
        write_string(file, item.location);
        file << ", date:";
        write_string(file, item.date);
        file << ", description:";
        write_string(file, item.description);
        file << ", severity:" << item.severity;
        file << ", priority:" << item.priority << "}";
    }
    file << "\n],\nsuspects: [\n";

    first = true;
    for (int i = 0; i < suspect_manager.get_suspect_ct(); i++)
    {
        Suspect item = suspect_manager.get_suspect(i);
        if (item.active != 1)
            {
                continue;
            }
        if (!first)
            {
                file << ",\n";
            }
        first = false;
        file << "{id:" << item.suspect_id << ", name:";
        write_string(file, item.name);
        file << ", age:";
        write_string(file, item.age);
        file << ", gender:";
        write_string(file, item.gender);
        file << ", address:";
        write_string(file, item.address);
        file << ", description:";
        write_string(file, item.description);
        file << "}";
    }
    file << "\n],\nevidence: [\n";

    first = true;
    for (int i = 0; i < evidence_manager.get_evidence_ct(); i++)
    {
        Evidence item = evidence_manager.get_evidence(i);
        if (item.active != 1)
            {
                continue;
            }
        if (!first)
            {
                file << ",\n";
            }
        first = false;
        file << "{id:" << item.evidence_id;
        file << ", caseId:" << item.case_id << ", type:";
        write_string(file, item.evidence_type);
        file << ", description:";
        write_string(file, item.description);
        file << ", date:";
        write_string(file, item.date);
        file << "}";
    }
    file << "\n],\nrelationships: [\n";

    for (int i = 0; i < relationship_manager.get_edge_ct(); i++)
    {
        if (i > 0)
           {
             file << ",\n";
           }
        file << "{type1:" << relationship_manager.get_edge_type1(i);
        file << ", id1:" << relationship_manager.get_edge_id1(i);
        file << ", type2:" << relationship_manager.get_edge_type2(i);
        file << ", id2:" << relationship_manager.get_edge_id2(i);
        file << "}";
    }
    file << "\n]\n};\n";
    file.close();
}