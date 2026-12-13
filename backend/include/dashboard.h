#ifndef DASHBOARD_H
#define DASHBOARD_H
#include "crime_manager.h"
#include "suspect_manager.h"
#include "evidence_manager.h"
#include "relationship.h"

void export_dashboard_data(
    CrimeManager &crime_manager,
    SuspectManager &suspect_manager,
    EvidenceManager &evidence_manager,
    RelationshipManager &relationship_manager
);
#endif