#ifndef CRIME_H
#define CRIME_H
#include <cstdint>
struct CrimeCase
{
    int32_t case_id;
    char crime_type[32];
    char location[64];
    char date[16];
    char description[256];
    int32_t severity;
    int32_t priority;
    uint8_t active;
};
#endif