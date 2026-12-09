#ifndef EVIDENCE_H
#define EVIDENCE_H
#include <cstdint>

struct Evidence
{
    int32_t evidence_id;
    int32_t case_id;
    char evidence_type[32];
    char description[256];
    char date[16];
    uint8_t active;
};
#endif