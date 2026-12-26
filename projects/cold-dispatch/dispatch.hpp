#pragma once
#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace cold {
using Money = std::int64_t;  // integer paise
struct Depot { std::string id; int crates; };
struct Store { std::string id; int demand, deadline_minutes; };
struct Lane {
    int depot, store, capacity, minutes, cost;
    bool refrigerated;
};
struct Plan {
    int delivered = 0;
    Money cost = 0;
    std::vector<int> shipped, unmet;
    std::vector<std::string> blocked;
    int cut_capacity = 0;
};

inline std::string exclusion(const Lane& lane, const Store& store) {
    if (!lane.refrigerated) return "unqualified";
    if (lane.minutes > store.deadline_minutes) return "late";
    return "";
}

namespace detail {
struct Edge { int to, reverse, left, initial; Money cost; };
struct Handle { int node, index; };

class Network {
    std::vector<std::vector<Edge>> graph;
    std::vector<Money> potential;
    std::vector<Handle> parent;
    static constexpr Money infinity = std::numeric_limits<Money>::max() / 4;

    // Initial forward costs are nonnegative. Shortest-path potentials keep
    // reverse edges usable by Dijkstra after earlier assignments are undone.
    bool path(int source, int sink, Plan& plan) {
        using Entry = std::pair<Money,int>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> q;
        std::vector<Money> dist(graph.size(), infinity);
        dist[source] = 0;
        q.emplace(0, source);
        while (!q.empty()) {
            auto [d, u] = q.top();
            q.pop();
            if (dist[u] != d) continue;
            for (int j = 0; j < static_cast<int>(graph[u].size()); ++j) {
                const auto& e = graph[u][j];
                if (!e.left) continue;
                Money next = d + e.cost + potential[u] - potential[e.to];
                if (next >= dist[e.to]) continue;
                dist[e.to] = next;
                parent[e.to] = {u, j};
                q.emplace(next, e.to);
            }
        }
        if (dist[sink] == infinity) {
            // Original capacity crossing the residual reachability cut
            // independently certifies the maximum number of crates.
            for (std::size_t u = 0; u < graph.size(); ++u)
                if (dist[u] != infinity)
                    for (const Edge& e : graph[u])
                        if (dist[e.to] == infinity) plan.cut_capacity += e.initial;
            return false;
        }
        for (std::size_t u = 0; u < graph.size(); ++u)
            if (dist[u] != infinity) potential[u] += dist[u];
        return true;
    }
public:
    explicit Network(int n) : graph(n), potential(n), parent(n) {}
    Handle add(int u, int v, int capacity, Money cost) {
        int i = static_cast<int>(graph[u].size()), j = static_cast<int>(graph[v].size());
        graph[u].push_back({v, j, capacity, capacity, cost});
        graph[v].push_back({u, i, 0, 0, -cost});
        return {u, i};
    }
    int used(Handle h) const {
        const Edge& e = graph[h.node][h.index];
        return e.initial - e.left;
    }
    void solve(int source, int sink, Plan& plan) {
        while (path(source, sink, plan)) {
            int amount = std::numeric_limits<int>::max();
            for (int v = sink; v != source; v = parent[v].node) {
                auto [u, j] = parent[v];
                amount = std::min(amount, graph[u][j].left);
            }
            for (int v = sink; v != source; v = parent[v].node) {
                auto [u, j] = parent[v];
                Edge& e = graph[u][j];
                e.left -= amount;
                graph[v][e.reverse].left += amount;
                plan.cost += amount * e.cost;
            }
            plan.delivered += amount;
        }
        if (plan.cut_capacity != plan.delivered) throw std::logic_error("flow/cut mismatch");
    }
};
} // namespace detail

inline Plan optimize(const std::vector<Depot>& depots, const std::vector<Store>& stores,
                     const std::vector<Lane>& lanes) {
    if (depots.empty() || stores.empty() || depots.size() > 500 ||
        stores.size() > 500 || lanes.size() > 50000)
        throw std::invalid_argument("expected 1..500 depots and stores, at most 50000 lanes");
    auto check = [](int n, int maximum, const char* label) {
        if (n < 0 || n > maximum) throw std::invalid_argument(label);
    };
    int n = static_cast<int>(depots.size()), m = static_cast<int>(stores.size());
    int source = n + m, sink = source + 1;
    detail::Network network(sink + 1);
    Plan plan;
    std::vector<detail::Handle> routes, outlets;
    for (int i = 0; i < n; ++i) {
        check(depots[i].crates, 10000, "bad stock");
        network.add(source, i, depots[i].crates, 0);
    }
    for (int i = 0; i < m; ++i) {
        check(stores[i].demand, 10000, "bad demand");
        check(stores[i].deadline_minutes, 10080, "bad deadline");
        outlets.push_back(network.add(n + i, sink, stores[i].demand, 0));
    }
    for (const auto& l : lanes) {
        check(l.depot, n-1, "unknown depot");
        check(l.store, m-1, "unknown store");
        check(l.minutes, 10080, "bad duration");
        check(l.capacity, 10000, "bad lane capacity");
        check(l.cost, 10000000, "bad unit cost");
        plan.blocked.push_back(exclusion(l, stores[l.store]));
        int limit = plan.blocked.back().empty() ? l.capacity : 0;
        routes.push_back(network.add(l.depot, n + l.store, limit, l.cost));
    }
    network.solve(source, sink, plan);
    for (auto route : routes) plan.shipped.push_back(network.used(route));
    for (int i = 0; i < m; ++i) plan.unmet.push_back(stores[i].demand - network.used(outlets[i]));
    return plan;
}
} // namespace cold
