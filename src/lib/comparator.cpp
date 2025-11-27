#include "comparator.hpp"
#include <map>
#include <algorithm>

std::map<std::string, std::vector<Packet>> Comparator::groupByArch(const std::vector<Packet>& packages) {
    std::map<std::string, std::vector<Packet>> groups;
    
    for (const auto& package : packages) {
        groups[package.getArch()].push_back(package);
    }
    
    return groups;
}