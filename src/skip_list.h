// A sorted linked list with fast lanes, so a search can skip over many elements.
#pragma once
#include <random>
#include <vector>

class SkipList {
    struct Node {
        int value;
        std::vector<Node*> next;  // next[0] is the full list, higher levels skip further
        Node(int value, int levels) : value(value), next(levels, nullptr) {}
    };

    static const int MAX_LEVELS = 20;
    Node head{0, MAX_LEVELS};
    int levels = 1;
    std::mt19937 random;

    // For each level, the last node before the value
    std::vector<Node*> findBefore(int value, int* steps = nullptr) const {
        std::vector<Node*> before(MAX_LEVELS, const_cast<Node*>(&head));
        Node* node = const_cast<Node*>(&head);
        for (int level = levels - 1; level >= 0; level--) {
            while (node->next[level] && node->next[level]->value < value) {
                node = node->next[level];
                if (steps) (*steps)++;
            }
            before[level] = node;
        }
        return before;
    }

public:
    explicit SkipList(unsigned seed = 1) : random(seed) {}
    SkipList(const SkipList&) = delete;
    SkipList& operator=(const SkipList&) = delete;

    ~SkipList() {
        for (Node* node = head.next[0]; node;) {
            Node* following = node->next[0];
            delete node;
            node = following;
        }
    }

    // Returns false if the value is already there. O(log n) on average.
    bool insert(int value) {
        std::vector<Node*> before = findBefore(value);
        if (before[0]->next[0] && before[0]->next[0]->value == value) return false;
        int height = 1;
        while (height < MAX_LEVELS && random() % 2) height++;  // flip a coin to go up
        if (height > levels) levels = height;
        Node* node = new Node(value, height);
        for (int level = 0; level < height; level++) {
            node->next[level] = before[level]->next[level];
            before[level]->next[level] = node;
        }
        return true;
    }

    // The number of steps taken to find the value, or -1 if it is not there
    int search(int value) const {
        int steps = 0;
        Node* node = findBefore(value, &steps)[0]->next[0];
        return node && node->value == value ? steps + 1 : -1;
    }

    bool remove(int value) {
        std::vector<Node*> before = findBefore(value);
        Node* node = before[0]->next[0];
        if (!node || node->value != value) return false;
        for (size_t level = 0; level < node->next.size(); level++) {
            before[level]->next[level] = node->next[level];
        }
        delete node;
        while (levels > 1 && !head.next[levels - 1]) levels--;
        return true;
    }

    int levelCount() const { return levels; }

    std::vector<int> level(int number) const {
        std::vector<int> values;
        if (number < 0 || number >= levels) return values;
        for (Node* node = head.next[number]; node; node = node->next[number]) values.push_back(node->value);
        return values;
    }
};
