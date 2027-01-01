// Problems where taking the best choice now also gives the best result at the end.
#pragma once
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <map>
#include <queue>
#include <string>
#include <vector>

struct Activity { int start, finish; };

// The most activities one person can do. Always take the one that finishes first. O(n log n).
inline std::vector<Activity> mostActivities(std::vector<Activity> all) {
    std::sort(all.begin(), all.end(), [](const Activity& a, const Activity& b) { return a.finish < b.finish; });
    std::vector<Activity> chosen;
    for (const Activity& a : all) {
        if (chosen.empty() || a.start >= chosen.back().finish) chosen.push_back(a);
    }
    return chosen;
}

// Each P can catch one T at most `reach` places away. Returns the most that can be caught. O(n).
inline int thievesCaught(const std::string& street, int reach) {
    std::vector<int> police, thieves;
    for (int i = 0; i < (int)street.size(); i++) {
        if (street[i] == 'P') police.push_back(i);
        if (street[i] == 'T') thieves.push_back(i);
    }
    size_t p = 0, t = 0;
    int caught = 0;
    while (p < police.size() && t < thieves.size()) {
        if (std::abs(police[p] - thieves[t]) <= reach) {
            caught++, p++, t++;
        } else if (police[p] < thieves[t]) {
            p++;  // this officer is too far behind for every thief that is left
        } else {
            t++;
        }
    }
    return caught;
}

struct Job { char name; int deadline, profit; };

// Each job takes one day. Returns the best plan, in the order of the days.
// Take the most profitable job first and put it on the latest free day before its deadline.
inline std::vector<Job> bestJobs(std::vector<Job> jobs) {
    std::sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) { return a.profit > b.profit; });
    std::map<int, Job> plan;
    for (const Job& job : jobs) {
        int day = std::min(job.deadline, (int)jobs.size());
        while (day > 0 && plan.count(day)) day--;
        if (day > 0) plan[day] = job;
    }
    std::vector<Job> result;
    for (auto& [day, job] : plan) result.push_back(job);
    return result;
}

// The number of bits a message needs with Huffman coding.
// Join the two rarest symbols again and again. Each join costs one bit for every symbol in it.
inline long long huffmanBits(const std::vector<int>& message) {
    std::map<int, long long> count;
    for (int symbol : message) count[symbol]++;
    std::priority_queue<long long, std::vector<long long>, std::greater<long long>> groups;
    for (auto& [symbol, times] : count) groups.push(times);
    long long bits = 0;
    while (groups.size() > 1) {
        long long joined = groups.top();
        groups.pop();
        joined += groups.top();
        groups.pop();
        bits += joined;
        groups.push(joined);
    }
    return bits;
}
