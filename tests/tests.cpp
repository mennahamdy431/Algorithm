// Small tests without a library. Many compare a fast answer with a slow, obvious one.
#include <iostream>
#include <random>
#include <set>

#include "../src/dynamic.h"
#include "../src/graphs.h"
#include "../src/greedy.h"
#include "../src/hashing.h"
#include "../src/rank_tree.h"
#include "../src/skip_list.h"
#include "../src/sorting.h"

using namespace std;

int passed = 0;

template <class T, class U>
void check(const string& name, const T& actual, const U& expected) {
    if (!(actual == expected)) {
        cerr << "FAILED: " << name << "\n";
        exit(1);
    }
    passed++;
}

mt19937 rng(7);

vector<int> randomList(int size, int low, int high) {
    vector<int> a(size);
    for (int& x : a) x = low + (int)(rng() % (high - low + 1));
    return a;
}

void sortingTests() {
    check("inversions of 3 2 1 4", countInversions({3, 2, 1, 4}), 3);
    for (int round = 0; round < 300; round++) {
        vector<int> a = randomList(1 + rng() % 40, -9, 9), sorted = a, moved = a;
        sort(sorted.begin(), sorted.end());
        long long moves = insertionSort(moved);
        check("insertion sort", moved, sorted);
        check("moves are inversions", moves, countInversions(a));
        for (size_t k = 1; k <= a.size(); k++) check("k-th smallest", kthSmallest(a, k), sorted[k - 1]);
    }
}

void hashingTests() {
    check("pairs", pairsWithSum({8, 7, 2, 5, 3, 1}, 10), (vector<pair<int, int>>{{8, 2}, {7, 3}}));
    check("equal values make several pairs", pairsWithSum({5, 5, 5}, 10).size(), 3u);
    check("first repeated", firstRepeated({5, 6, 3, 4, 3, 6, 4}), 1);
    check("nothing repeated", firstRepeated({1, 2, 3}), -1);
    check("grouped", groupEqual({5, 4, 5, 5, 3, 1, 2, 2, 4}), (vector<int>{5, 5, 5, 4, 4, 3, 1, 2, 2}));
    auto rows = hashJoin({{"E1", "Jack"}, {"E2", "Mary"}},
                         {{"TV", "E1", "Mark"}, {"Radio", "E9", "Susan"}, {"Lamp", "E2", "Adam"}});
    check("join skips unknown sellers", rows.size(), 2u);
    check("join finds the seller", rows[1].seller, string("Mary"));
}

void structureTests() {
    SkipList list;
    RankTree tree;
    set<int> real;
    for (int round = 0; round < 5000; round++) {
        int value = rng() % 1000;
        bool added = real.insert(value).second;
        check("skip list insert", list.insert(value), added);
        check("tree insert", tree.insert(value), added);
    }
    int position = 0;
    for (int value : real) check("rank", tree.rank(value), ++position);
    check("rank of a missing value", tree.rank(5000), -1);
    check("tree size", tree.size(), (int)real.size());
    for (int round = 0; round < 2000; round++) {
        int value = rng() % 1000;
        check("skip list search", list.search(value) != -1, real.count(value) == 1);
        check("skip list remove", list.remove(value), real.erase(value) == 1);
    }
    check("skip list keeps order", list.level(0), vector<int>(real.begin(), real.end()));
    for (int value : vector<int>(real.begin(), real.end())) list.remove(value);
    check("empty skip list", list.search(1), -1);

    RankTree inOrder;
    for (int i = 0; i < 1000; i++) inOrder.insert(i);
    check("sorted input stays balanced", inOrder.height() <= 14, true);
}

void graphTests() {
    Graph homework{7, {{0, 1, 2}, {0, 2, 4}, {0, 3, 1}, {1, 3, 3}, {1, 4, 10}, {2, 3, 2},
                       {2, 5, 5}, {3, 4, 7}, {3, 5, 8}, {3, 6, 4}, {4, 6, 6}, {5, 6, 1}}};
    check("prim on the assignment graph", totalWeight(prim(homework)), 16);
    check("kruskal on the assignment graph", totalWeight(kruskal(homework)), 16);

    Graph triangle{3, {{0, 1, 100}, {0, 2, 200}, {1, 2, 50}}};
    Route route = shortestPath(triangle, 2, 0);
    check("shortest length", route.length, 150);
    check("shortest path", route.path, (vector<int>{2, 1, 0}));
    check("no way", shortestPath({2, {}}, 0, 1).length, -1);

    for (int round = 0; round < 200; round++) {
        int n = 2 + rng() % 8;
        Graph g{n, {}};
        for (int i = 1; i < n; i++) g.edges.push_back({(int)(rng() % i), i, (int)(rng() % 20)});
        for (int i = 0; i < n; i++) g.edges.push_back({(int)(rng() % n), (int)(rng() % n), (int)(rng() % 20)});
        check("prim equals kruskal", totalWeight(prim(g)), totalWeight(kruskal(g)));
        // Floyd-Warshall tries every middle point, which is slow but simple
        vector<vector<long long>> d(n, vector<long long>(n, 1000000));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (const Edge& e : g.edges) {
            d[e.from][e.to] = min(d[e.from][e.to], (long long)e.weight);
            d[e.to][e.from] = min(d[e.to][e.from], (long long)e.weight);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        for (int j = 0; j < n; j++) check("dijkstra", shortestPath(g, 0, j).length, d[0][j]);
    }
}

int caughtByTryingAll(const string& street, int reach, size_t i, vector<bool>& used) {
    while (i < street.size() && street[i] != 'P') i++;
    if (i >= street.size()) return 0;
    int best = caughtByTryingAll(street, reach, i + 1, used);
    for (int j = max(0, (int)i - reach); j <= min((int)street.size() - 1, (int)i + reach); j++) {
        if (street[j] == 'T' && !used[j]) {
            used[j] = true;
            best = max(best, 1 + caughtByTryingAll(street, reach, i + 1, used));
            used[j] = false;
        }
    }
    return best;
}

void greedyTests() {
    auto chosen = mostActivities({{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 8}, {5, 9},
                                  {6, 10}, {8, 11}, {8, 12}, {2, 13}, {12, 14}});
    check("activities", chosen.size(), 4u);
    check("last activity", chosen.back().start, 12);

    check("thieves 1", thievesCaught("PTTPT", 1), 2);
    check("thieves 2", thievesCaught("TTPPTP", 2), 3);
    for (int round = 0; round < 500; round++) {
        string street;
        for (int i = 0; i < 9; i++) street += rng() % 2 ? 'P' : 'T';
        int reach = 1 + rng() % 4;
        vector<bool> used(street.size(), false);
        check("thieves, trying everything", thievesCaught(street, reach), caughtByTryingAll(street, reach, 0, used));
    }

    string names;
    for (const Job& job : bestJobs({{'a', 2, 100}, {'b', 1, 19}, {'c', 2, 27}, {'d', 1, 25}, {'e', 3, 15}})) names += job.name;
    check("jobs", names, string("cae"));

    check("huffman", huffmanBits({1, 2, 1, 3, 1, 2, 1}), 10);
    check("one symbol needs no bits", huffmanBits({4}), 0);
}

long long slowAckermann(long long m, long long n) {
    if (m == 0) return n + 1;
    return n == 0 ? slowAckermann(m - 1, 1) : slowAckermann(m - 1, slowAckermann(m, n - 1));
}

void dynamicTests() {
    check("all negative", bestSumWithoutNeighbours({-1, -5}), 0);
    for (int round = 0; round < 200; round++) {
        vector<int> a = randomList(1 + rng() % 12, -10, 10);
        long long best = 0;
        for (int mask = 0; mask < (1 << a.size()); mask++) {
            if (mask & (mask << 1)) continue;
            long long sum = 0;
            for (size_t i = 0; i < a.size(); i++) if (mask >> i & 1) sum += a[i];
            best = max(best, sum);
        }
        check("best sum, trying everything", bestSumWithoutNeighbours(a), best);
    }
    ChainPlan plan = matrixChain({30, 35, 15, 5, 10, 20, 25});
    check("matrix chain cost", plan.multiplications, 15125);
    check("matrix chain order", plan.order, string("((A1 x (A2 x A3)) x ((A4 x A5) x A6))"));
    check("removals", fewestRemovals({1, 4, 1, 1}), 2);
    check("removals, second sample", fewestRemovals({1, 0, 1, 0, 1}), 3);
    for (int m = 0; m <= 3; m++)
        for (int n = 0; n <= 6; n++) check("ackermann", ackermann(m, n), slowAckermann(m, n));
    check("ackermann 4 1", ackermann(4, 1), 65533);
}

int main() {
    sortingTests();
    hashingTests();
    structureTests();
    graphTests();
    greedyTests();
    dynamicTests();
    cout << "All " << passed << " checks passed\n";
}
