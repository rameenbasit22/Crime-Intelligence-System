#include "bst.h"
BST::BST()
{
    root = nullptr;
}
BST::~BST()
{
    delete_tree(root);
}
BST::Node *BST::insert(Node *curr, CrimeCase crime)
{
    if (curr == nullptr)
    {
        Node *node2 = new Node;
        node2->crime = crime;
        node2->left = nullptr;
        node2->right = nullptr;
        return node2;
    }
    if (crime.case_id < curr->crime.case_id)
    {
        curr->left = insert(curr->left, crime);
    }
    else if (crime.case_id > curr->crime.case_id)
    {
        curr->right = insert(curr->right, crime);
    }
    return curr;
}
void BST::insert(CrimeCase crime)
{
    root = insert(root, crime);
}
BST::Node *BST::search(Node *curr, int case_id)
{
    if (curr == nullptr || curr->crime.case_id == case_id)
    {
        return curr;
    }
    if (case_id < curr->crime.case_id)
    {
        return search(curr->left, case_id);
    }
    return search(curr->right, case_id);
}
CrimeCase BST::search(int case_id)
{
    Node *res = search(root, case_id);
    if (res == nullptr)
    {
        return CrimeCase{};
    }
    return res->crime;
}
void BST::delete_tree(Node *curr)
{
    if (curr == nullptr)
    {
        return;
    }
    delete_tree(curr->left);
    delete_tree(curr->right);
    delete curr;
}
void BST::update(int case_id, CrimeCase crime)
{
    Node *curr = search(root, case_id);
    if (curr != nullptr)
    {
        curr->crime = crime;
    }
}