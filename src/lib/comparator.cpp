#include "comparator.hpp"
#include "api.hpp"
#include <map>
#include <set>
#include <unordered_map>
#include <json/json.h>
#include <sstream>

std::string Comparator::generateJSON(const std::map<std::string, std::vector<Packet>>& groups1,
                                   const std::map<std::string, std::vector<Packet>>& groups2) {
    Json::Value result;
    
    std::set<std::string> allArchs = getAllArchitectures(groups1, groups2);

    for (const auto& arch : allArchs) {
        Json::Value archResult;

        const std::vector<Packet>& packages1 = (groups1.find(arch) != groups1.end()) ? groups1.at(arch) : std::vector<Packet>();
        const std::vector<Packet>& packages2 = (groups2.find(arch) != groups2.end()) ? groups2.at(arch) : std::vector<Packet>();
        
        std::unordered_map<std::string, const Packet*> pkgMap1, pkgMap2;
        
        for (const auto& pkg : packages1) {
            pkgMap1[pkg.getName()] = &pkg;
        }
        for (const auto& pkg : packages2) {
            pkgMap2[pkg.getName()] = &pkg;
        }

        for (const auto& [name, pkg] : pkgMap1) {
            if (pkgMap2.find(name) == pkgMap2.end()) {
                archResult["only_in_first"].append(name);
            }
        }
        
        for (const auto& [name, pkg] : pkgMap2) {
            if (pkgMap1.find(name) == pkgMap1.end()) {
                archResult["only_in_second"].append(name);
            }
        }
        
        for (const auto& [name, pkg1] : pkgMap1) {
            auto it = pkgMap2.find(name);
            if (it != pkgMap2.end()) {
                const Packet* pkg2 = it->second;
                if (pkg1->compareDate(*pkg2)) {
                    Json::Value newerPkg;
                    newerPkg["name"] = name;
                    newerPkg["first_version"] = pkg1->getVersionRelease();
                    newerPkg["second_version"] = pkg2->getVersionRelease();
                    archResult["newer_in_first"].append(newerPkg);
                }
            }
        }
        
        for (const auto& [name, pkg2] : pkgMap2) {
            auto it = pkgMap1.find(name);
            if (it != pkgMap1.end()) {
                const Packet* pkg1 = it->second;
                if (pkg2->compareDate(*pkg1)) {
                    Json::Value newerPkg;
                    newerPkg["name"] = name;
                    newerPkg["first_version"] = pkg1->getVersionRelease();
                    newerPkg["second_version"] = pkg2->getVersionRelease();
                    archResult["newer_in_second"].append(newerPkg);
                }
            }
        }
        
        result[arch] = archResult;
    }
    
    Json::StreamWriterBuilder writer;
    writer["indentation"] = "  ";
    return Json::writeString(writer, result);
}

std::set<std::string> Comparator::getAllArchitectures(
    const std::map<std::string, std::vector<Packet>>& groups1,
    const std::map<std::string, std::vector<Packet>>& groups2) {
    
    std::set<std::string> allArchs;
    for (const auto& [arch, _] : groups1) allArchs.insert(arch);
    for (const auto& [arch, _] : groups2) allArchs.insert(arch);
    return allArchs;
}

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