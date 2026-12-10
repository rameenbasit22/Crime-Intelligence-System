#ifndef STORAGE_H
#define STORAGE_H
#include "crime_manager.h"

class Storage
{
public:
    static bool save_cases(CrimeManager &manager, const char *filename);
    static bool load_cases(CrimeManager &manager, const char *filename);
};
#endif