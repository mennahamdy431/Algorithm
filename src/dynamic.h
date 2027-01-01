// Solving a big problem by saving the answers to smaller ones.
#pragma once
#include <algorithm>
#include <climits>
#include <stdexcept>
#include <string>
#include <vector>

// The largest sum without taking two neighbours. An empty choice is allowed. O(n).
inline long long bestSumWithoutNeighbours(const std::vector<int>& a) {
    long long best = 0, bestBefore = 0;
    for (int value : a) {
        long long withValue = bestBefore + value;
        bestBefore = best;
        best = std::max(best, withValue);
    }
    return best;
}

struct ChainPlan { long long multiplications; std::string order; };

// The cheapest order to multiply a chain of matrices. Matrix i is sizes[i] by sizes[i + 1]. O(n^3).
inline ChainPlan matrixChain(const std::vector<int>& sizes) {
    int n = (int)sizes.size() - 1;
    if (n < 1) throw std::invalid_argument("At least one matrix is needed");
    std::vector<std::vector<long long>> cost(n, std::vector<long long>(n, 0));
    std::vector<std::vector<int>> split(n, std::vector<int>(n, 0));
    for (int length = 2; length <= n; length++) {
        for (int i = 0; i + length <= n; i++) {
            int j = i + length - 1;
            cost[i][j] = LLONG_MAX;
            for (int k = i; k < j; k++) {
                long long total = cost[i][k] + cost[k + 1][j] + (long long)sizes[i] * sizes[k + 1] * sizes[j + 1];
                if (total < cost[i][j]) cost[i][j] = total, split[i][j] = k;
            }
        }
    }
    struct Writer {
        const std::vector<std::vector<int>>& split;
        std::string write(int i, int j) const {
            if (i == j) return "A" + std::to_string(i + 1);
            return "(" + write(i, split[i][j]) + " x " + write(split[i][j] + 1, j) + ")";
        }
    };
    return {cost[0][n - 1], Writer{split}.write(0, n - 1)};
}

// The fewest operations to empty a list of counts, where one operation takes 1 from
// neighbours in a row, or any amount from a single place. Divide and conquer, O(n^2).
inline int fewestRemovals(const std::vector<int>& counts, int left, int right, int removed) {
    if (left >= right) return 0;
    int lowest = (int)(std::min_element(counts.begin() + left, counts.begin() + right) - counts.begin());
    int together = counts[lowest] - removed + fewestRemovals(counts, left, lowest, counts[lowest])
                   + fewestRemovals(counts, lowest + 1, right, counts[lowest]);
    return std::min(right - left, together);
}

inline int fewestRemovals(const std::vector<int>& counts) {
    return fewestRemovals(counts, 0, (int)counts.size(), 0);
}

// The Ackermann function grows so fast that recursion fails at (4, 1), which needs billions of
// calls. For m up to 3 there is a short formula, and (4, n) is a tower of powers of 2.
inline long long ackermann(int m, int n) {
    if (m < 0 || n < 0) throw std::invalid_argument("m and n can't be negative");
    if (m == 0) return n + 1LL;
    if (m == 1) return n + 2LL;
    if (m == 2) return 2LL * n + 3;
    if (m == 3 && n <= 59) return (1LL << (n + 3)) - 3;
    if (m == 4 && n == 0) return 13;
    if (m == 4 && n == 1) return 65533;
    if (m == 5 && n == 0) return 65533;
    throw std::overflow_error("The answer does not fit in 64 bits");
}
