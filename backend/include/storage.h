#ifndef STORAGE_H
#define STORAGE_H
#include "crime_manager.h"
#include "suspect_manager.h"
#include "evidence_manager.h"
#include "relationship.h"

class Storage
{
public:
    static bool save_cases(CrimeManager &manager, const char *filename);
    static bool load_cases(CrimeManager &manager, const char *filename);

    static bool save_suspects(SuspectManager &manager, const char *filename);
    static bool load_suspects(SuspectManager &manager, const char *filename);

    static bool save_evidence(EvidenceManager &manager, const char *filename);
    static bool load_evidence(EvidenceManager &manager, const char *filename);

    static bool save_relationships(RelationshipManager &manager, const char *filename);
    static bool load_relationships(
    RelationshipManager &manager,
    CrimeManager &crime_manager,
    SuspectManager &suspect_manager,
    EvidenceManager &evidence_manager,
    const char *filename
    );
    static bool append_index(int record_type, int record_id, long long file_position, bool active,
    const char *filename);
};
#endif