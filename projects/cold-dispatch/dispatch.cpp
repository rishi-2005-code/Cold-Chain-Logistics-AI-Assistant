#include "dispatch.hpp"
#include <iostream>
#include <map>
#include <sstream>

using namespace cold;

int main() {
    std::vector<Depot> depots;
    std::vector<Store> stores;
    std::vector<Lane> lanes;
    std::map<std::string,int> d, s;
    std::string line;
    int row = 0;
    try {
        while (std::getline(std::cin, line)) {
            ++row;
            std::istringstream in(line.substr(0, line.find('#')));
            std::string type, id, dest, extra;
            if (!(in >> type)) continue;
            if (!(in >> id) || id.size() > 64) throw std::invalid_argument("missing or long ID");
            if (type == "depot") {
                int count;
                if (!(in >> count) || depots.size() >= 500 || !d.emplace(id, depots.size()).second)
                    throw std::invalid_argument("bad or duplicate depot");
                depots.push_back({id, count});
            } else if (type == "store") {
                int need, limit;
                if (!(in >> need >> limit) || stores.size() >= 500 || !s.emplace(id, stores.size()).second)
                    throw std::invalid_argument("bad or duplicate store");
                stores.push_back({id, need, limit});
            } else if (type == "lane") {
                Lane lane{};
                int qualified;
                if (!(in >> dest >> lane.capacity >> lane.minutes >> lane.cost >> qualified)
                    || (qualified != 0 && qualified != 1) || !d.count(id) || !s.count(dest)
                    || lanes.size() >= 50000) throw std::invalid_argument("bad lane or unknown endpoint");
                lane.depot = d.at(id);
                lane.store = s.at(dest);
                lane.refrigerated = qualified != 0;
                lanes.push_back(lane);
            } else throw std::invalid_argument("expected depot, store or lane");
            if (in >> extra) throw std::invalid_argument("extra field");
        }
    } catch (const std::exception& e) {
        std::cerr << "line " << row << ": " << e.what() << '\n';
        return 2;
    }
    try {
        Plan p = optimize(depots, stores, lanes);
        std::cout << "delivered=" << p.delivered << " cost_paise=" << p.cost
                  << " min_cut=" << p.cut_capacity << '\n';
        for (std::size_t i = 0; i < lanes.size(); ++i) {
            auto l = lanes[i];
            std::cout << "lane " << i+1 << ' ' << depots[l.depot].id << " -> " << stores[l.store].id
                      << " crates=" << p.shipped[i];
            if (!p.blocked[i].empty()) std::cout << " excluded=" << p.blocked[i];
            std::cout << '\n';
        }
        for (std::size_t j = 0; j < stores.size(); ++j)
            std::cout << "store " << stores[j].id << " shortfall=" << p.unmet[j] << '\n';
    } catch (const std::exception& e) {
        std::cerr << "invalid scenario: " << e.what() << '\n';
        return 2;
    }
}
