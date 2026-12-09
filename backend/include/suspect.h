#ifndef SUSPECT_H
#define SUSPECT_H
#include <cstdint>

struct Suspect
{
    int32_t suspect_id;
    char name[64];
    char age[8];
    char gender[16];
    char address[128];
    char description[256];
    uint8_t active;
};
#endif