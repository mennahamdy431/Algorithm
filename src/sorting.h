// Sorting, and questions that sorting answers quickly.
#pragma once
#include <stdexcept>
#include <utility>
#include <vector>

// Insertion sort. Returns how many times an element moved one place.
// O(n^2): fine for small or almost sorted lists.
inline long long insertionSort(std::vector<int>& a) {
    long long moves = 0;
    for (size_t i = 1; i < a.size(); i++) {
        int value = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > value) {
            a[j] = a[j - 1];
            j--;
            moves++;
        }
        a[j] = value;
    }
    return moves;
}

// Sorts a[left, right) with merge sort and counts inversions: pairs in the wrong order.
inline long long mergeCount(std::vector<int>& a, std::vector<int>& spare, size_t left, size_t right) {
    if (right - left < 2) return 0;
    size_t middle = left + (right - left) / 2;
    long long count = mergeCount(a, spare, left, middle) + mergeCount(a, spare, middle, right);

    size_t i = left, j = middle;
    for (size_t k = left; k < right; k++) {
        if (j == right || (i < middle && a[i] <= a[j])) {
            spare[k] = a[i++];
        } else {
            // a[j] is smaller than everything still waiting on the left side
            count += middle - i;
            spare[k] = a[j++];
        }
    }
    for (size_t k = left; k < right; k++) a[k] = spare[k];
    return count;
}

// O(n log n). The answer always equals the moves that insertion sort would make.
inline long long countInversions(std::vector<int> a) {
    std::vector<int> spare(a.size());
    return mergeCount(a, spare, 0, a.size());
}

// The k-th smallest element, where k starts at 1. O(n) on average, without sorting.
inline int kthSmallest(std::vector<int> a, size_t k) {
    if (k < 1 || k > a.size()) throw std::invalid_argument("k must be from 1 to the size");
    size_t left = 0, right = a.size() - 1, target = k - 1;
    while (left < right) {
        // The middle is a safer pivot than the end when the list is already sorted
        int pivot = a[left + (right - left) / 2];
        size_t i = left, less = left, greater = right;
        // Three groups: smaller, equal, larger. Equal values are finished at once
        while (i <= greater) {
            if (a[i] < pivot) std::swap(a[i++], a[less++]);
            else if (a[i] > pivot) {
                std::swap(a[i], a[greater]);
                if (greater == 0) break;
                greater--;
            } else i++;
        }
        if (target < less) right = less - 1;
        else if (target > greater) left = greater + 1;
        else return pivot;
    }
    return a[left];
}
