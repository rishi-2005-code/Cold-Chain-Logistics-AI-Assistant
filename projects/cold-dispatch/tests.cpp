#include "dispatch.hpp"
#include <iostream>
#include <random>

using namespace cold;

static void check(bool ok) {
    if (!ok) throw std::runtime_error("dispatch invariant failed");
}

// A deliberately slow oracle: enumerate every legal quantity on every lane.
// No residual graph, potentials or production eligibility helper are shared.
using Score = std::pair<int,Money>;  // maximize (crates, -cost)
static Score brute(std::vector<Depot>& d, std::vector<Store>& s,
                   const std::vector<Lane>& a, std::size_t i = 0) {
    if (i == a.size()) return {0, 0};
    auto l = a[i];
    auto& stock = d[l.depot].crates;
    auto& demand = s[l.store].demand;
    int cap = !l.refrigerated || l.minutes > s[l.store].deadline_minutes
            ? 0 : std::min({stock, demand, l.capacity});
    Score best{0,0};
    for (int x = 0; x <= cap; ++x) {
        stock -= x;
        demand -= x;
        auto [n, profit] = brute(d, s, a, i+1);
        stock += x;
        demand += x;
        best = std::max(best, Score{n+x, profit - Money(x)*l.cost});
    }
    return best;
}

int main() {
    const auto wide = optimize({{"a",10000}}, {{"b",10000,60}}, {{0,0,10000,60,10000000,true}});
    check(wide.delivered == 10000 && wide.cost == 100000000000LL);
    auto empty = optimize({{"a",5}}, {{"b",3,0}}, {});
    check(empty.unmet[0] == 3 && empty.cut_capacity == 0);
    auto swap = optimize({{"a",1},{"b",1}}, {{"x",1,1},{"y",1,1}},
        {{0,0,1,1,1,true},{0,1,1,1,2,true},{1,0,1,1,2,true},{1,1,1,1,99,true}});
    check(swap.cost == 4 && swap.shipped == std::vector<int>({0,1,1,0}));
    for (auto bad : std::vector<Lane>{{-1,0,1,1,0,true},{0,0,1,1,-1,true},{0,0,1,-1,0,true}}) {
        bool rejected = false;
        try { optimize({{"a",1}}, {{"b",1,1}}, {bad}); }
        catch (const std::invalid_argument&) { rejected = true; }
        check(rejected);
    }
    std::mt19937 rng(917);
    auto pick = [&](int n){ return static_cast<int>(rng()%n); };
    for (int t = 0; t < 3000; ++t) {
        std::vector<Depot> d{{"a",pick(5)},{"b",pick(5)}};
        std::vector<Store> s{{"x",pick(5),3},{"y",pick(5),4},{"z",pick(5),5}};
        std::vector<Lane> a;
        for (int k = 0; k < 8; ++k)
            a.push_back({pick(2),pick(3),pick(4),pick(6),pick(12),pick(5)!=0});
        auto p = optimize(d,s,a);
        check(Score{p.delivered,-p.cost} == brute(d,s,a));
        check(p.delivered == p.cut_capacity);
        Money cost = 0;
        int shipped = 0;
        for (std::size_t k = 0; k < a.size(); ++k) {
            auto l = a[k];
            int x = p.shipped[k];
            check(x >= 0 && x <= l.capacity);
            check(!x || (l.refrigerated && l.minutes <= s[l.store].deadline_minutes));
            d[l.depot].crates -= x;
            s[l.store].demand -= x;
            cost += Money(x)*l.cost;
            shipped += x;
        }
        for (auto site : d) check(site.crates >= 0);
        for (std::size_t j = 0; j < s.size(); ++j)
            check(s[j].demand >= 0 && s[j].demand == p.unmet[j]);
        check(shipped == p.delivered && cost == p.cost);
    }
    std::cout << "3000 exhaustive comparisons and dispatch checks passed\n";
}
