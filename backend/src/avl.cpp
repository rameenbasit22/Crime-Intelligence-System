#include "avl.h"
AVL::AVL()
{
    root = nullptr;
}
AVL::~AVL()
{
    delete_tree(root);
}
int AVL::get_height(Node *node)
{
    if (node == nullptr)
    {
        return 0;
    }
    return node->height;
}
int AVL::get_balance(Node *node)
{
    if (node == nullptr)
    {
        return 0;
    }
    return get_height(node->left) - get_height(node->right);
}
AVL::Node *AVL::right_rotate(Node *y)
{
    Node *x = y->left;
    Node *temp = x->right;
    x->right = y;
    y->left = temp;
    int left_height = get_height(y->left);
    int right_height = get_height(y->right);

    if (left_height > right_height) 
    {
    y->height = 1 + left_height;
    } 
    else {
    y->height = 1 + right_height;
    }

    left_height = get_height(x->left);
    right_height = get_height(x->right);

    if (left_height > right_height) 
    {
    x->height = 1 + left_height;
    } 
    else {
    x->height = 1 + right_height;
    }
    return x;
}
AVL::Node *AVL::left_rotate(Node *x)
{
    Node *y = x->right;
    Node *temp = y->left;
    y->left = x;
    x->right = temp;
    int left_height = get_height(x->left);
    int right_height = get_height(x->right);

    if (left_height > right_height) 
    {
    x->height = 1 + left_height;
    } 
    else 
    {
    x->height = 1 + right_height;
    }

    left_height = get_height(y->left);
    right_height = get_height(y->right);

    if (left_height > right_height) 
    {
    y->height = 1 + left_height;
    } 
    else 
    {
    y->height = 1 + right_height;
    }
    return y;
}
AVL::Node *AVL::insert(Node *node, CrimeCase crime)
{
    if (node == nullptr)
    {
        Node *node2 = new Node;
        node2->crime = crime;
        node2->left = nullptr;
        node2->right = nullptr;
        node2->height = 1;
        return node2;
    }
    if (crime.case_id < node->crime.case_id)
    {
        node->left = insert(node->left, crime);
    }
    else if (crime.case_id > node->crime.case_id)
    {
        node->right = insert(node->right, crime);
    }
    else
    {
        return node;
    }
    int left_height = get_height(node->left);
    int right_height = get_height(node->right);

   if (left_height > right_height) 
   {
    node->height = 1 + left_height;
   } 
   else 
   {
    node->height = 1 + right_height;
   }

    int balance = get_balance(node);
    // LL case
    if (balance > 1 && crime.case_id < node->left->crime.case_id)
    {
        return right_rotate(node);
    }
    // RR case
    if (balance < -1 && crime.case_id > node->right->crime.case_id)
    {
        return left_rotate(node);
    }
    // LR case
    if (balance > 1 && crime.case_id > node->left->crime.case_id)
    {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }
    // RL case
    if (balance < -1 && crime.case_id < node->right->crime.case_id)
    {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }
    return node;
}
void AVL::insert(CrimeCase crime)
{
    root = insert(root, crime);
}
AVL::Node *AVL::search(Node *node, int case_id)
{
    if (node == nullptr || node->crime.case_id == case_id)
    {
        return node;
    }
    if (case_id < node->crime.case_id)
    {
        return search(node->left, case_id);
    }
    return search(node->right, case_id);
}
CrimeCase AVL::search(int case_id)
{
    Node *res = search(root, case_id);
    if (res == nullptr)
    {
        return CrimeCase{};
    }
    return res->crime;
}
int AVL::get_root_id()
{
    if (root == nullptr)
    {
        return 0;
    }
    return root->crime.case_id;
}
int AVL::get_tree_height()
{
    return get_height(root);
}
void AVL::delete_tree(Node *node)
{
    if (node == nullptr)
    {
        return;
    }
    delete_tree(node->left);
    delete_tree(node->right);
    delete node;
}
void AVL::update(int case_id, CrimeCase crime)
{
    Node *curr = search(root, case_id);
    if (curr != nullptr)
    {
        curr->crime = crime;
    }
}