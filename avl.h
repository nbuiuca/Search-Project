#pragma once
// avl.h
#ifndef AVL_H
#define AVL_H

class AVL {
private:
    struct Node {
        int data;
        int height;
        Node* left;
        Node* right;
        Node(int val) : data(val), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root;

    int getHeight(Node* n);
    int getBalance(Node* n);
    Node* rightRotate(Node* y);
    Node* leftRotate(Node* x);
    Node* insert(Node* node, int val);
    Node* remove(Node* node, int val);
    Node* minValueNode(Node* node);
    bool search(Node* node, int val) const;

public:
    AVL() : root(nullptr) {}
    void insert(int val);
    bool remove(int val);
    bool search(int val) const;
};

#endif
// avl.cpp
#include "avl.h"
#include <algorithm>

int AVL::getHeight(Node* n) {
    return n ? n->height : 0;
}

int AVL::getBalance(Node* n) {
    return n ? getHeight(n->left) - getHeight(n->right) : 0;
}

AVL::Node* AVL::rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
    return x;
}

AVL::Node* AVL::leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
    return y;
}

AVL::Node* AVL::insert(Node* node, int val) {
    if (!node) return new Node(val);
    if (val < node->data) node->left = insert(node->left, val);
    else if (val > node->data) node->right = insert(node->right, val);
    else return node;

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    // Rotations
    if (balance > 1 && val < node->left->data) return rightRotate(node);
    if (balance < -1 && val > node->right->data) return leftRotate(node);
    if (balance > 1 && val > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && val < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void AVL::insert(int val) {
    root = insert(root, val);
}

bool AVL::search(Node* node, int val) const {
    if (!node) return false;
    if (val == node->data) return true;
    if (val < node->data) return search(node->left, val);
    return search(node->right, val);
}

bool AVL::search(int val) const {
    return search(root, val);
}

AVL::Node* AVL::minValueNode(Node* node) {
    Node* current = node;
    while (current && current->left) current = current->left;
    return current;
}

AVL::Node* AVL::remove(Node* root, int key) {
    if (!root) return root;

    if (key < root->data) root->left = remove(root->left, key);
    else if (key > root->data) root->right = remove(root->right, key);
    else {
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;
            if (!temp) {
                temp = root;
                root = nullptr;
            }
            else *root = *temp;
            delete temp;
        }
        else {
            Node* temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = remove(root->right, temp->data);
        }
    }

    if (!root) return root;

    root->height = 1 + std::max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

bool AVL::remove(int val) {
    if (!search(val)) return false;
    root = remove(root, val);
    return true;
}