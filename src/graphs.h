// Cheapest networks and shortest paths. Vertices are numbered from 0.
#pragma once
#include <algorithm>
#include <functional>
#include <numeric>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

struct Edge { int from, to, weight; };

struct Graph {
    int size;
    std::vector<Edge> edges;  // each edge works in both directions

    void check() const {
        for (const Edge& e : edges) {
            if (e.from < 0 || e.to < 0 || e.from >= size || e.to >= size)
                throw std::invalid_argument("An edge uses a vertex that does not exist");
        }
    }

    std::vector<std::vector<std::pair<int, int>>> neighbours() const {
        check();
        std::vector<std::vector<std::pair<int, int>>> list(size);
        for (const Edge& e : edges) {
            list[e.from].push_back({e.to, e.weight});
            list[e.to].push_back({e.from, e.weight});
        }
        return list;
    }
};

// Keeps track of which vertices are already connected.
class Groups {
    std::vector<int> parent, size;

public:
    explicit Groups(int n) : parent(n), size(n, 1) { std::iota(parent.begin(), parent.end(), 0); }

    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];  // shorten the path as we go
        return x;
    }

    // Returns false if both were already in the same group
    bool join(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

// Minimum spanning tree: connect every vertex for the lowest total weight.
// Kruskal takes the cheapest edge that does not close a loop. O(E log E).
inline std::vector<Edge> kruskal(Graph graph) {
    graph.check();
    std::sort(graph.edges.begin(), graph.edges.end(),
              [](const Edge& a, const Edge& b) { return a.weight < b.weight; });
    Groups groups(graph.size);
    std::vector<Edge> tree;
    for (const Edge& e : graph.edges) {
        if (groups.join(e.from, e.to)) tree.push_back(e);
    }
    if ((int)tree.size() != graph.size - 1) throw std::invalid_argument("The graph is not connected");
    return tree;
}

// Prim grows one tree from vertex 0, always adding the nearest vertex. O(E log E).
inline std::vector<Edge> prim(const Graph& graph) {
    auto near = graph.neighbours();
    std::vector<bool> inTree(graph.size, false);
    using Option = std::pair<int, std::pair<int, int>>;  // weight, then (from, to)
    std::priority_queue<Option, std::vector<Option>, std::greater<Option>> options;
    std::vector<Edge> tree;
    auto add = [&](int v) {
        inTree[v] = true;
        for (auto [to, weight] : near[v]) {
            if (!inTree[to]) options.push({weight, {v, to}});
        }
    };
    add(0);
    while (!options.empty()) {
        auto [weight, ends] = options.top();
        options.pop();
        if (inTree[ends.second]) continue;
        tree.push_back({ends.first, ends.second, weight});
        add(ends.second);
    }
    if ((int)tree.size() != graph.size - 1) throw std::invalid_argument("The graph is not connected");
    return tree;
}

inline long long totalWeight(const std::vector<Edge>& edges) {
    long long total = 0;
    for (const Edge& e : edges) total += e.weight;
    return total;
}

struct Route {
    long long length;       // -1 when there is no way to get there
    std::vector<int> path;
};

// Dijkstra: the shortest way from one vertex to another. Weights can't be negative. O(E log E).
inline Route shortestPath(const Graph& graph, int start, int goal) {
    auto near = graph.neighbours();
    for (const Edge& e : graph.edges) {
        if (e.weight < 0) throw std::invalid_argument("Weights can't be negative");
    }
    std::vector<long long> distance(graph.size, -1);
    std::vector<int> previous(graph.size, -1);
    std::vector<bool> done(graph.size, false);
    using Stop = std::pair<long long, int>;
    std::priority_queue<Stop, std::vector<Stop>, std::greater<Stop>> queue;
    distance.at(start) = 0;
    queue.push({0, start});
    while (!queue.empty()) {
        int v = queue.top().second;
        queue.pop();
        if (done[v]) continue;  // an older, longer way to the same vertex
        done[v] = true;
        for (auto [to, weight] : near[v]) {
            long long length = distance[v] + weight;
            if (distance[to] < 0 || length < distance[to]) {
                distance[to] = length;
                previous[to] = v;
                queue.push({length, to});
            }
        }
    }
    Route route{distance.at(goal), {}};
    if (route.length >= 0) {
        for (int v = goal; v != -1; v = previous[v]) route.path.push_back(v);
        std::reverse(route.path.begin(), route.path.end());
    }
    return route;
}
