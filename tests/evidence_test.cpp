#include <iostream>
#include <cstring>
#include "evidence_manager.h"
using namespace std;

Evidence create_evidence(int id, int case_id, const char *type)
{
    Evidence item{};
    item.evidence_id = id;
    item.case_id = case_id;
    strncpy(item.evidence_type, type, sizeof(item.evidence_type) - 1);
    strncpy(item.description, "Evidence test record", sizeof(item.description) - 1);
    strncpy(item.date, "2026-12-10", sizeof(item.date) - 1);
    return item;
}
int main()
{
    EvidenceManager manager;
    manager.add_evidence(create_evidence(1, 101, "CCTV"));
    manager.add_evidence(create_evidence(2, 101, "Fingerprint"));
    manager.add_evidence(create_evidence(3, 102, "Document"));
    cout << "Initial evidence count: "<< manager.get_active_evidence_ct() << endl;
    
    bool updated = manager.update_evidence(2, create_evidence(2, 101, "DNA"));
    if (updated)
    {
        cout << "Evidence 2 updated successfully." << endl;
    }

    Evidence found = manager.search_evidence(2);
    cout << "Updated evidence type: "<< found.evidence_type << endl;

    bool deleted = manager.delete_evidence(3);
    if (deleted)
    {
        cout << "Evidence 3 deleted successfully." << endl;
    }

    Evidence deleted_item = manager.search_evidence(3);
    if (deleted_item.evidence_id == 0)
    {
        cout << "Deleted evidence search: Evidence not found." << endl;
    }

    cout << "Total stored evidence: "<< manager.get_evidence_ct() << endl;
    cout << "Active evidence count: "<< manager.get_active_evidence_ct() << endl;
    return 0;
}