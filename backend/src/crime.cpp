#include "crime_manager.h"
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
    return avl.search(case_id);
}
CrimeCase CrimeManager::search_case_bst(int case_id)
{
    return bst.search(case_id);
}
void CrimeManager::sort_cases(int option)
{
    cases.sort(option);
}
CrimeCase CrimeManager::get_case(int index)
{
    return cases.get(index);
}
int CrimeManager::get_case_ct()
{
    return cases.get_size();
}