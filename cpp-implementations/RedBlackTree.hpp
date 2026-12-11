#pragma once

#include <iostream>
#include <initializer_list> 
#include <utility>

// 先不管深/浅copy了吧
template <typename T>
class LLRB {
protected:
    struct Node {
        T key;
        Node* left;
        Node* right;
        bool red;

        explicit Node(const T& item) 
        : key(item), left(nullptr), right(nullptr), red(true) {}
    };

    Node* root = nullptr;

    void _rotate_left(Node* n) {
        if (n->left == nullptr) {return;}
        Node* temp = n->left->right;
        n->left->right = n;
        n->left = temp;
    }

    void _rotate_right(Node* n) {
        if (n->right == nullptr) {return;}
        Node* temp = n->right->left;
        n->right->left = n;
        n->right = temp;

    }

    void _flip(Node* n) {
        if (n) n->red = !(n->red);
        if (n->left) n->left = !(n->left);
        if (n->right) n->right = !(n->right);
    }

    bool _isRed(Node* n) {
        return n != nullptr && n->red;
    }

    Node* _balance(Node* n) {
        if (!_isRed(n->left) && _isRed(n->right)) {_rotate_left(n);}
        if (n->left != nullptr && _isRed(n->left) && _isRed(n->left->left)) {_rotate_right(n);}
        if (_isRed(n->left) && _isRed(n->right)) {_flip(n);}
        return n;
    }

    Node* _move_left(Node* n) {

    }

    Node* _move_right(Node* n) {

    }

    bool _search(Node* n, const T& item) const {
        if (n == nullptr) return false;
        if (n->key == item) return true;
        if (item < n->key) return _search(n->left, item);
        return _search(n->right, item);
    }

    Node* _insert(Node* n, const T& item) {
        if (n == nullptr) {return new Node(item);}

        if (item < n->key) {n->left = _insert(n->left, item);}
        else if (item > n->key) {n->right = _insert(n->right, item);}

        return _balance(n);
    }


    Node* _erase(Node* n, const T& item) {

    }

    void _clear(Node* node) {
        if (node == nullptr) return;
        _clear(node->left);
        _clear(node->right);
        delete node;
    }

public:
    LLRB() = default;

    explicit LLRB(const T& item) : root(new Node(item)) {}

    ~BST() {_clear(root);}

    bool empty() const {
        return root == nullptr; 
    }

    bool search(const T& item) const {
        return _search(root, item);
    }

    void insert(const T& item) {
        root = _insert(root, item);
    }

    void erase(const T& item) {
        root = _erase(root, item);
    }

};

class RedBlackTree {

};