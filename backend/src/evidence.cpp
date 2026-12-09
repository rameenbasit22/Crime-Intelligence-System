#include "evidence_manager.h"
EvidenceManager::EvidenceManager()
{
    size = 0;
    capacity = 2;
    evidence = new Evidence[capacity];
}
EvidenceManager::~EvidenceManager()
{
    delete[] evidence;
}
void EvidenceManager::resize()
{
    capacity = capacity * 2;
    Evidence *new_evidence = new Evidence[capacity];
    for (int i = 0; i < size; i++)
    {
        new_evidence[i] = evidence[i];
    }
    delete[] evidence;
    evidence = new_evidence;
}
int EvidenceManager::find_idx(int evidence_id)
{
    for (int i = 0; i < size; i++)
    {
        if (evidence[i].evidence_id == evidence_id)
        {
            return i;
        }
    }
    return -1;
}
bool EvidenceManager::add_evidence(Evidence item)
{
    if (item.evidence_id <= 0 || item.case_id <= 0)
    {
        return false;
    }
    if (find_idx(item.evidence_id) != -1)
    {
        return false;
    }
    if (size == capacity)
    {
        resize();
    }
    item.active = 1;
    evidence[size] = item;
    size++;
    return true;
}
Evidence EvidenceManager::search_evidence(int evidence_id)
{
    int idx = find_idx(evidence_id);
    if (idx == -1 || evidence[idx].active == 0)
    {
        return Evidence{};
    }
    return evidence[idx];
}
bool EvidenceManager::update_evidence(int evidence_id, Evidence updated_item)
{
    int idx = find_idx(evidence_id);
    if (idx == -1 || evidence[idx].active == 0)
    {
        return false;
    }
    updated_item.evidence_id = evidence_id;
    updated_item.active = 1;
    evidence[idx] = updated_item;

    return true;
}
bool EvidenceManager::delete_evidence(int evidence_id)
{
    int idx = find_idx(evidence_id);
    if (idx == -1 || evidence[idx].active == 0)
    {
        return false;
    }
    evidence[idx].active = 0;
    return true;
}
Evidence EvidenceManager::get_evidence(int idx)
{
    if (idx < 0 || idx >= size)
    {
        return Evidence{};
    }
    return evidence[idx];
}
int EvidenceManager::get_evidence_ct()
{
    return size;
}
int EvidenceManager::get_active_evidence_ct()
{
    int ct = 0;
    for (int i = 0; i < size; i++)
    {
        if (evidence[i].active == 1)
        {
            ct++;
        }
    }
    return ct;
}