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
    Node *insert(Node *curr, CrimeCase crime);
    Node *search(Node *curr, int case_id);
    void delete_tree(Node *curr);
public:
    BST();
    ~BST();
    void insert(CrimeCase crime);
    CrimeCase search(int case_id);
    void update(int case_id, CrimeCase crime);
};
#endif