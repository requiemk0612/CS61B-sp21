#pragma once

#include <iostream>
#include <initializer_list> // 这个头在哪几行的代码里用到了？
#include <utility>

template <typename T>
class BST {
protected:
    struct Node {
        T key;
        Node* left;
        Node* right;

        explicit Node(const T& item) : key(item), left(nullptr), right(nullptr) {} // explicit关键字是什么？构造函数的: xxx是什么意思？为什么函数体是空的？
    };

    Node* root = nullptr;

    Node* _find_leftest(Node* node) const { // 这个把const写在函数签名后面是什么意思？
        if (node == nullptr) return nullptr;
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* _find_rightest(Node* node) const {
        if (node == nullptr) return nullptr;
        while (node->right != nullptr) {
            node = node->right;
        }
        return node;
    }

    bool _search(Node* node, const T& item) const {
        if (node == nullptr) return false;
        if (item == node->key) return true;
        if (item < node->key) return _search(node->left, item);
        return _search(node->right, item);
    }

    Node* _insert(Node* node, const T& item) {
        if (node == nullptr) return new Node(item);

        if (item < node->key) {
            node->left = _insert(node->left, item);
        } else if (item > node->key) {
            node->right = _insert(node->right, item);
        }
        return node;
    }

    Node* _erase(Node* node, const T& item) {
        if (node == nullptr) return nullptr;

        if (item < node->key) {
            node->left = _erase(node->left, item);
        } else if (item > node->key) {
            node->right = _erase(node->right, item);
        } else {
            // 情况 1 & 2：无子节点或只有一个子节点
            if (node->left == nullptr) {
                Node* right_child = node->right;
                delete node;
                return right_child;
            }
            if (node->right == nullptr) {
                Node* left_child = node->left;
                delete node;
                return left_child;
            }
            // 情况 3：有两个子节点，用后继节点（右子树最左节点）替换
            Node* successor = _find_leftest(node->right);
            node->key = successor->key;
            node->right = _erase(node->right, successor->key);
        }
        return node;
    }

    void _clear(Node* node) {
        if (node == nullptr) return;
        _clear(node->left);
        _clear(node->right);
        delete node;
    }

    Node* _clone(Node* node) const {
        if (node == nullptr) return nullptr;
        Node* copy = new Node(node->key);
        copy->left = _clone(node->left);
        copy->right = _clone(node->right);
        return copy;
    }

public:
    BST() = default; // 编译器具体会怎么执行default构造函数呢？

    explicit BST(const T& item) : root(new Node(item)) {}

    BST(std::initializer_list<T> items) {
        for (const T& item : items) {
            insert(item);
        }
    }

    ~BST() {
        _clear(root);
    }

    BST(const BST& other) : root(_clone(other.root)) {}

    BST& operator=(const BST& other) {
        if (this != &other) {
            Node* new_root = _clone(other.root);
            _clear(root);
            root = new_root;
        }
        return *this;
    }

    BST(BST&& other) noexcept : root(other.root) { // noexcept什么意思？为什么写两个&？
        other.root = nullptr;
    }

    BST& operator=(BST&& other) noexcept {
        if (this != &other) {
            _clear(root);
            root = other.root;
            other.root = nullptr;
        }
        return *this;
    }

    bool empty() const {
        return root == nullptr; //原先的树为什么不析构？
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
