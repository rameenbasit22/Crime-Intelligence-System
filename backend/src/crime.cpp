#include "crime_manager.h"
int CrimeManager::find_idx(int case_id)
{
    for (int i = 0; i < cases.get_size(); i++)
    {
        CrimeCase crime = cases.get(i);
        if (crime.case_id == case_id)
        {
            return i;
        }
    }
    return -1;
}
bool CrimeManager::add_case(CrimeCase crime)
{
    if (crime.case_id <= 0)
    {
        return false;
    }
    CrimeCase exist = bst.search(crime.case_id);
    if (exist.case_id == crime.case_id)
    {
        return false;
    }
    crime.active = 1;
    cases.add(crime);
    bst.insert(crime);
    avl.insert(crime);
    bloom.add(crime.case_id);
    return true;
}
CrimeCase CrimeManager::search_case(int case_id)
{
    if (!bloom.contain(case_id))
    {
        return CrimeCase{};
    }
    CrimeCase crime = avl.search(case_id);
    if (crime.case_id == 0 || crime.active == 0)
    {
        return CrimeCase{};
    }
    return crime;
}
CrimeCase CrimeManager::search_case_bst(int case_id)
{
    CrimeCase crime = bst.search(case_id);
    if (crime.case_id == 0 || crime.active == 0)
    {
        return CrimeCase{};
    }
    return crime;
}
bool CrimeManager::update_case(int case_id, CrimeCase updated_crime)
{
    int idx = find_idx(case_id);
    if (idx == -1)
    {
        return false;
    }
    CrimeCase exist = cases.get(idx);
    if (exist.active == 0)
    {
        return false;
    }
    updated_crime.case_id = case_id;
    updated_crime.active = 1;
    cases.update(idx, updated_crime);
    bst.update(case_id, updated_crime);
    avl.update(case_id, updated_crime);
    return true;
}
bool CrimeManager::delete_case(int case_id)
{
    int idx = find_idx(case_id);
    if (idx == -1)
    {
        return false;
    }
    CrimeCase crime = cases.get(idx);
    if (crime.active == 0)
    {
        return false;
    }
    crime.active = 0;
    cases.update(idx, crime);
    bst.update(case_id, crime);
    avl.update(case_id, crime);
    return true;
}
void CrimeManager::sort_cases(int choice)
{
    cases.sort(choice);
}
CrimeCase CrimeManager::get_case(int idx)
{
    return cases.get(idx);
}
int CrimeManager::get_case_ct()
{
    return cases.get_size();
}
int CrimeManager::get_active_case_ct()
{
    int ct = 0;
    for (int i = 0; i < cases.get_size(); i++)
    {
        if (cases.get(i).active == 1)
        {
            ct++;
        }
    }
    return ct;
}
