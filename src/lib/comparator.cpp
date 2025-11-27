#include "comparator.hpp"
#include <map>
#include <algorithm>
#include "api.hpp"
#include <set>

std::string Comparator::compareBranches(const std::string& branch1, const std::string& branch2) {
    API api;
    
    auto packages1 = api.getBranchPackages(branch1);
    auto packages2 = api.getBranchPackages(branch2);
    
    auto groups1 = groupByArch(packages1);
    auto groups2 = groupByArch(packages2);
    
    return generateJSON(groups1, groups2);
}

std::map<std::string, std::vector<Packet>> Comparator::groupByArch(const std::vector<Packet>& packages) {
    std::map<std::string, std::vector<Packet>> groups;
    
    for (const auto& package : packages) {
        groups[package.getArch()].push_back(package);
    }
    
    return groups;
}