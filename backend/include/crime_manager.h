#ifndef CRIME_MANAGER_H
#define CRIME_MANAGER_H
#include "crime.h"
#include "dynamic_array.h"
#include "bst.h"
#include "avl.h"
#include "bloom_filter.h"

class CrimeManager
{
private:
    DynamicArray cases;
    BST bst;
    AVL avl;
    BloomFilter bloom;
public:
    bool add_case(CrimeCase crime);
    CrimeCase search_case(int case_id);
    CrimeCase search_case_bst(int case_id);
    void sort_cases(int option);
    CrimeCase get_case(int index);
    int get_case_ct();
};
#endif
