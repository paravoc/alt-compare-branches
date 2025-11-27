#pragma once

#include <string>
#include <vector>
#include <map>
#include "packet.hpp"
#include<set>

class Comparator {
public:
    std::string compareBranches(const std::string& branch1, const std::string& branch2);
    
private:
    std::map<std::string, std::vector<Packet>> groupByArch(const std::vector<Packet>& packages);
    std::string generateJSON(const std::map<std::string, std::vector<Packet>>& groups1, const std::map<std::string, std::vector<Packet>>& groups2);
     std::set<std::string> getAllArchitectures(const std::map<std::string, std::vector<Packet>>& groups1,
                                            const std::map<std::string, std::vector<Packet>>& groups2);
};