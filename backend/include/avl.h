#ifndef AVL_H
#define AVL_H
#include "crime.h"

class AVL
{
private:
    struct Node
    {
        CrimeCase crime;
        Node *left;
        Node *right;
        int height;
    };
    Node *root;
    int get_height(Node *node);
    int get_balance(Node *node);
    Node *right_rotate(Node *y);
    Node *left_rotate(Node *x);
    Node *insert(Node *node, CrimeCase crime);
    Node *search(Node *node, int case_id);
    void delete_tree(Node *node);
public:
    AVL();
    ~AVL();
    void insert(CrimeCase crime);
    CrimeCase search(int case_id);
    void update(int case_id, CrimeCase crime);
    int get_root_id();
    int get_tree_height();
};
#endif