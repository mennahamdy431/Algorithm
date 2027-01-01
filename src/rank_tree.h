// An AVL tree that also knows each value's position in sorted order.
#pragma once
#include <algorithm>
#include <memory>

class RankTree {
    struct Node {
        int value, height = 1, size = 1;
        std::unique_ptr<Node> left, right;
        explicit Node(int value) : value(value) {}
    };
    using Tree = std::unique_ptr<Node>;
    Tree root;

    static int height(const Tree& t) { return t ? t->height : 0; }
    static int size(const Tree& t) { return t ? t->size : 0; }
    static int balance(const Tree& t) { return height(t->left) - height(t->right); }

    static void update(Tree& t) {
        t->height = 1 + std::max(height(t->left), height(t->right));
        t->size = 1 + size(t->left) + size(t->right);
    }

    static void rotateRight(Tree& t) {
        Tree top = std::move(t->left);
        t->left = std::move(top->right);
        update(t);
        top->right = std::move(t);
        update(top);
        t = std::move(top);
    }

    static void rotateLeft(Tree& t) {
        Tree top = std::move(t->right);
        t->right = std::move(top->left);
        update(t);
        top->left = std::move(t);
        update(top);
        t = std::move(top);
    }

    static bool insert(Tree& t, int value) {
        if (!t) {
            t = std::make_unique<Node>(value);
            return true;
        }
        if (value == t->value) return false;
        if (!insert(value < t->value ? t->left : t->right, value)) return false;
        update(t);
        if (balance(t) > 1) {
            if (balance(t->left) < 0) rotateLeft(t->left);
            rotateRight(t);
        } else if (balance(t) < -1) {
            if (balance(t->right) > 0) rotateRight(t->right);
            rotateLeft(t);
        }
        return true;
    }

public:
    // Returns false if the value is already there. O(log n).
    bool insert(int value) { return insert(root, value); }

    // The position of the value in sorted order, from 1, or -1 if it is not there. O(log n).
    int rank(int value) const {
        int smaller = 0;
        const Node* node = root.get();
        while (node) {
            if (value < node->value) {
                node = node->left.get();
            } else {
                smaller += size(node->left);
                if (value == node->value) return smaller + 1;
                smaller++;
                node = node->right.get();
            }
        }
        return -1;
    }

    int size() const { return size(root); }
    int height() const { return height(root); }
};
