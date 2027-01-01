// Using hash tables to avoid comparing every pair.
#pragma once
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// Every pair of values that adds up to the target. O(n) plus the number of pairs found.
inline std::vector<std::pair<int, int>> pairsWithSum(const std::vector<int>& a, int target) {
    std::unordered_map<long long, int> seen;
    std::vector<std::pair<int, int>> pairs;
    for (int value : a) {
        long long partner = (long long)target - value;
        auto found = seen.find(partner);
        if (found != seen.end()) {
            for (int i = 0; i < found->second; i++) pairs.push_back({(int)partner, value});
        }
        seen[value]++;
    }
    return pairs;
}

// The index of the first element that appears again later, or -1. O(n).
inline int firstRepeated(const std::vector<int>& a) {
    std::unordered_set<int> seen;
    int answer = -1;
    // Going backwards, the last repeat we meet is the first one in the list
    for (int i = (int)a.size() - 1; i >= 0; i--) {
        if (!seen.insert(a[i]).second) answer = i;
    }
    return answer;
}

// Put equal elements next to each other, in order of first appearance. O(n).
inline std::vector<int> groupEqual(const std::vector<int>& a) {
    std::unordered_map<int, int> count;
    for (int value : a) count[value]++;
    std::vector<int> result;
    for (int value : a) {
        result.insert(result.end(), count[value], value);
        count[value] = 0;
    }
    return result;
}

struct Employee { std::string id, name; };
struct Sale { std::string product, soldBy, customer; };
struct JoinedRow { std::string product, seller, customer; };

// A hash join, which is how databases often connect two tables.
// Build a table from one side, then look up each row of the other. O(n + m), not O(n * m).
inline std::vector<JoinedRow> hashJoin(const std::vector<Employee>& employees, const std::vector<Sale>& sales) {
    std::unordered_map<std::string, std::string> nameOf;
    for (const Employee& e : employees) nameOf[e.id] = e.name;
    std::vector<JoinedRow> rows;
    for (const Sale& s : sales) {
        auto seller = nameOf.find(s.soldBy);
        if (seller != nameOf.end()) rows.push_back({s.product, seller->second, s.customer});
    }
    return rows;
}
