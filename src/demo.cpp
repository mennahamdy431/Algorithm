// Shows what each group of algorithms does, and how much a better one saves.
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>

#include "dynamic.h"
#include "graphs.h"
#include "greedy.h"
#include "hashing.h"
#include "rank_tree.h"
#include "skip_list.h"
#include "sorting.h"

using namespace std;

template <class Action>
double milliseconds(Action action) {
    auto start = chrono::steady_clock::now();
    action();
    return chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
}

int main() {
    Graph cities{5, {{0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 5}, {2, 3, 8}, {3, 4, 3}}};
    Route route = shortestPath(cities, 0, 4);
    cout << "Shortest path from 0 to 4: ";
    for (int v : route.path) cout << v << " ";
    cout << "(length " << route.length << ")\n";
    cout << "Cheapest network: " << totalWeight(kruskal(cities)) << "\n";

    ChainPlan plan = matrixChain({30, 35, 15, 5, 10, 20, 25});
    cout << "Matrix chain: " << plan.order << ", " << plan.multiplications << " multiplications\n";
    cout << "Huffman bits for 1 2 1 3 1 2 1: " << huffmanBits({1, 2, 1, 3, 1, 2, 1}) << "\n\n";

    cout << "Counting inversions, in milliseconds\n";
    cout << setw(10) << "size" << setw(16) << "insertion sort" << setw(12) << "merge sort" << "\n";
    mt19937 random(1);
    for (int size : {10000, 20000, 40000, 80000}) {
        vector<int> numbers(size);
        for (int& x : numbers) x = (int)(random() % 1000000);
        vector<int> copy = numbers;
        long long slow = 0, fast = 0;
        double slowTime = milliseconds([&] { slow = insertionSort(copy); });
        double fastTime = milliseconds([&] { fast = countInversions(numbers); });
        if (slow != fast) return 1;
        cout << setw(10) << size << setw(16) << fixed << setprecision(1) << slowTime << setw(12) << fastTime << "\n";
    }

    const int size = 100000;
    SkipList list;
    RankTree tree;
    long long steps = 0;
    for (int i = 0; i < size; i++) list.insert(i), tree.insert(i);
    for (int i = 0; i < 1000; i++) steps += list.search((int)(random() % size));
    cout << "\nFinding one of " << size << " sorted values\n"
         << "  plain linked list: about " << size / 2 << " steps\n"
         << "  skip list: " << steps / 1000 << " steps on average\n"
         << "  AVL tree: at most " << tree.height() << " steps\n";
}
