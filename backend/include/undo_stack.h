#ifndef UNDO_STACK_H
#define UNDO_STACK_H
#include "crime.h"

enum UndoAction
{
    UNDO_ADD = 1,
    UNDO_UPDATE = 2,
    UNDO_DELETE = 3
};

struct UndoEntry
{
    int action;
    int user_id;
    int case_id;
    CrimeCase before;
};

struct UndoNode
{
    UndoEntry entry;
    UndoNode *below;
};

class UndoStack
{
public:
    UndoStack();
    ~UndoStack();
    UndoStack(const UndoStack &other) = delete;
    UndoStack &operator=(const UndoStack &other) = delete;

    void push(const UndoEntry &entry);
    bool pop(UndoEntry &entry);
    bool peek(UndoEntry &entry) const;
    int size() const;
    bool is_empty() const;

private:
    UndoNode *top;
    int count;
};
#endif