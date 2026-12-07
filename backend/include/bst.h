#ifndef BST_H
#define BST_H
#include "crime.h"
class BST
{
private:
    struct Node
    {
        CrimeCase crime;
        Node *left;
        Node *right;
    };
    Node *root;
    Node *insert(Node *current, CrimeCase crime);
    Node *search(Node *current, int case_id);
    void delete_tree(Node *current);

public:
    BST();
    ~BST();
    void insert(CrimeCase crime);
    CrimeCase search(int case_id);
};
#endif