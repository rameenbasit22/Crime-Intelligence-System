#ifndef SUSPECT_MANAGER_H
#define SUSPECT_MANAGER_H
#include "suspect.h"

class SuspectManager
{
private:
    Suspect *suspects;
    int size;
    int capacity;
    void resize();
    int suspect_idx(int suspect_id);

public:
    SuspectManager();
    ~SuspectManager();
    bool add_suspect(Suspect suspect);
    Suspect search_suspect(int suspect_id);
    bool update_suspect(int suspect_id, Suspect updated_suspect);
    bool delete_suspect(int suspect_id);
    Suspect get_suspect(int idx);
    int get_suspect_ct();
    int get_active_suspect_ct();
};
#endif