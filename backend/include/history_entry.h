#ifndef HISTORY_ENTRY_H
#define HISTORY_ENTRY_H
#include <cstdint>

enum ActionType
{
    ACTION_SIGNUP = 1,
    ACTION_CONFIG = 2,
    ACTION_ADD = 3,
    ACTION_UPDATE = 4,
    ACTION_DELETE = 5,
    ACTION_UNDO = 6,
    ACTION_ARCHIVE = 7
};

enum RecordType
{
    RECORD_USER = 1,
    RECORD_CONFIG = 2,
    RECORD_CASE = 3,
    RECORD_SUSPECT = 4,
    RECORD_EVIDENCE = 5,
    RECORD_RELATIONSHIP = 6,
    RECORD_ARCHIVE = 7
};

struct HistoryEntry
{
    int32_t entry_id;
    int64_t timestamp;
    int32_t user_id;
    int32_t action_type;
    int32_t record_type;
    int32_t record_id;
    char summary[96];
};
#endif
