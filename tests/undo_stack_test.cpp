#include "undo_stack.h"
#include <cstring>
#include <iostream>
using namespace std;

static UndoEntry make_entry(int action, int user, int case_id)
{
    UndoEntry e;
    memset(&e, 0, sizeof(e));
    e.action = action;
    e.user_id = user;
    e.case_id = case_id;
    e.before.case_id = case_id;
    e.before.severity = 5;
    return e;
}

int main()
{
    int failed = 0;
    UndoStack stack;
    UndoEntry e;

    if (!stack.is_empty() || stack.size() != 0 || stack.pop(e) || stack.peek(e))
    {
        cout << "empty stack failed" << endl;
        failed++;
    }

    stack.push(make_entry(UNDO_ADD, 1, 10));
    stack.push(make_entry(UNDO_UPDATE, 2, 11));
    stack.push(make_entry(UNDO_DELETE, 3, 12));

    if (stack.size() != 3 || stack.is_empty())
    {
        cout << "size after push failed" << endl;
        failed++;
    }

    if (!stack.peek(e) || e.case_id != 12 || stack.size() != 3)
    {
        cout << "peek failed" << endl;
        failed++;
    }

    if (!stack.pop(e) || e.case_id != 12 || e.action != UNDO_DELETE || e.user_id != 3)
    {
        cout << "pop last in first out failed" << endl;
        failed++;
    }
    if (!stack.pop(e) || e.case_id != 11 || e.before.severity != 5)
    {
        cout << "pop second failed" << endl;
        failed++;
    }

    stack.push(make_entry(UNDO_ADD, 4, 13));
    if (!stack.pop(e) || e.case_id != 13 || !stack.pop(e) || e.case_id != 10 || stack.pop(e) || !stack.is_empty())
    {
        cout << "push after pop failed" << endl;
        failed++;
    }

    UndoStack big;
    for (int i = 1; i <= 20000; i++)
    {
        big.push(make_entry(UNDO_ADD, 1, i));
    }
    bool order = big.size() == 20000;
    for (int i = 20000; i >= 1; i--)
    {
        if (!big.pop(e) || e.case_id != i)
        {
            order = false;
        }
    }
    if (!order || !big.is_empty())
    {
        cout << "many entries failed" << endl;
        failed++;
    }

    if (failed == 0)
    {
        cout << "all undo stack tests passed" << endl;
    }
    return failed;
}