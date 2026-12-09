#include "suspect_manager.h"
SuspectManager::SuspectManager()
{
    size = 0;
    capacity = 2;
    suspects = new Suspect[capacity];
}
SuspectManager::~SuspectManager()
{
    delete[] suspects;
}
void SuspectManager::resize()
{
    capacity = capacity * 2;
    Suspect *new_suspects = new Suspect[capacity];
    for (int i = 0; i < size; i++)
    {
        new_suspects[i] = suspects[i];
    }
    delete[] suspects;
    suspects = new_suspects;
}
int SuspectManager::suspect_idx(int suspect_id)
{
    for (int i = 0; i < size; i++)
    {
        if (suspects[i].suspect_id == suspect_id)
        {
            return i;
        }
    }
    return -1;
}
bool SuspectManager::add_suspect(Suspect suspect)
{
    if (suspect.suspect_id <= 0)
    {
        return false;
    }
    if (suspect_idx(suspect.suspect_id) != -1)
    {
        return false;
    }
    if (size == capacity)
    {
        resize();
    }
    suspect.active = 1;
    suspects[size] = suspect;
    size++;
    return true;
}
Suspect SuspectManager::search_suspect(int suspect_id)
{
    int idx = suspect_idx(suspect_id);
    if (idx == -1 || suspects[idx].active == 0)
    {
        return Suspect{};
    }
    return suspects[idx];
}
bool SuspectManager::update_suspect(int suspect_id,Suspect updated_suspect)
{
    int idx = suspect_idx(suspect_id);
    if (idx == -1 || suspects[idx].active == 0)
    {
        return false;
    }
    updated_suspect.suspect_id = suspect_id;
    updated_suspect.active = 1;
    suspects[idx] = updated_suspect;
    return true;
}
bool SuspectManager::delete_suspect(int suspect_id)
{
    int idx = suspect_idx(suspect_id);
    if (idx == -1 || suspects[idx].active == 0)
    {
        return false;
    }
    suspects[idx].active = 0;

    return true;
}
Suspect SuspectManager::get_suspect(int idx)
{
    if (idx < 0 || idx >= size)
    {
        return Suspect{};
    }
    return suspects[idx];
}
int SuspectManager::get_suspect_ct()
{
    return size;
}
int SuspectManager::get_active_suspect_ct()
{
    int ct = 0;
    for (int i = 0; i < size; i++)
    {
        if (suspects[i].active == 1)
        {
            ct++;
        }
    }
    return ct;
}