#pragma once

#include <string>
#include <vector>
#include "packet.hpp"

class API {
public:
    std::vector<Packet> getBranchPackages(const std::string& branch);
    
private:
    std::string downloadFromAPI(const std::string& branch);
    std::vector<Packet> parseJSON(const std::string& jsonData);
};