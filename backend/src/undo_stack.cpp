#include "undo_stack.h"
using namespace std;

UndoStack::UndoStack()
{
    top = nullptr;
    count = 0;
}

UndoStack::~UndoStack()
{
    while (top != nullptr)
    {
        UndoNode *below = top->below;
        delete top;
        top = below;
    }
}

void UndoStack::push(const UndoEntry &entry)
{
    UndoNode *fresh = new UndoNode;
    fresh->entry = entry;
    fresh->below = top;
    top = fresh;
    count++;
}

bool UndoStack::pop(UndoEntry &entry)
{
    if (top == nullptr)
    {
        return false;
    }
    entry = top->entry;
    UndoNode *below = top->below;
    delete top;
    top = below;
    count--;
    return true;
}

bool UndoStack::peek(UndoEntry &entry) const
{
    if (top == nullptr)
    {
        return false;
    }
    entry = top->entry;
    return true;
}

int UndoStack::size() const
{
    return count;
}

bool UndoStack::is_empty() const
{
    return count == 0;
}