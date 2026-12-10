#ifndef EVIDENCE_MANAGER_H
#define EVIDENCE_MANAGER_H
#include "evidence.h"

class EvidenceManager
{
private:
    Evidence *evidence;
    int size;
    int capacity;
    void resize();
    int find_idx(int evidence_id);

public:
    EvidenceManager();
    ~EvidenceManager();
    bool add_evidence(Evidence item);
    Evidence search_evidence(int evidence_id);
    bool update_evidence(int evidence_id, Evidence updated_item);
    bool delete_evidence(int evidence_id);
    Evidence get_evidence(int idx);
    int get_evidence_ct();
    int get_active_evidence_ct();
};
#endif