#include <iostream>
#include "avl.h"
using namespace std;
void add_case(AVL &tree, int id)
{
    CrimeCase crime{};
    crime.case_id = id;
    tree.insert(crime);
}
bool test_rotation(const char *name, int a, int b, int c)
{
    AVL tree;
    add_case(tree, a);
    add_case(tree, b);
    add_case(tree, c);
    cout << name << endl;
    cout << "Root ID: " << tree.get_root_id() << endl;
    cout << "Tree height: " << tree.get_tree_height() << endl;
    if (tree.get_root_id() == 20 && tree.get_tree_height() == 2)
    {
        cout << "Rotation passed!" << endl << endl;
        return true;
    }
    cout << "Rotation failed!" << endl << endl;
    return false;
}
int main()
{
    cout << "Testing AVL Tree..." << endl << endl;
    if (!test_rotation("Testing LL rotation:", 30, 20, 10))
    {
        return 1;
    }
    if (!test_rotation("Testing RR rotation:", 10, 20, 30))
    {
        return 1;
    }
    if (!test_rotation("Testing LR rotation:", 30, 10, 20))
    {
        return 1;
    }
    if (!test_rotation("Testing RL rotation:", 10, 30, 20))
    {
        return 1;
    }
    AVL tree;
    add_case(tree, 50);
    add_case(tree, 30);
    add_case(tree, 70);
    add_case(tree, 20);
    add_case(tree, 40);

    cout << "Testing case search..." << endl;
    CrimeCase res = tree.search(40);
    if (res.case_id == 40)
    {
        cout << "Case 40 found successfully!" << endl;
    }
    else
    {
        cout << "Search test failed!" << endl;
        return 1;
    }
    res = tree.search(100);
    if (res.case_id == 0)
    {
        cout << "Missing case handled correctly!" << endl;
    }
    else
    {
        cout << "Missing case test failed!" << endl;
        return 1;
    }
    cout <<endl<< "All AVL Tree tests passed!" << endl;
    return 0;
}