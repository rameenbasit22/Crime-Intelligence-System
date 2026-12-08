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
    int find_idx(int case_id);

public:
    bool add_case(CrimeCase crime);
    CrimeCase search_case(int case_id);
    CrimeCase search_case_bst(int case_id);
    bool update_case(int case_id, CrimeCase updated_crime);
    bool delete_case(int case_id);
    void sort_cases(int choice);
    CrimeCase get_case(int idx);
    int get_case_ct();
    int get_active_case_ct();
};
#endif