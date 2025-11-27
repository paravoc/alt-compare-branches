#include "packet.hpp"
#include <json/json.h>

Packet::Packet(const Json::Value& json) {
    name_ = json["name"].asString();
    version_ = json["version"].asString();
    release_ = json["release"].asString();
    arch_ = json["arch"].asString();
    disttag_ = json["disttag"].asString();
    source_ = json["source"].asString();
    epoch_ = json["epoch"].asInt();
    buildtime_ = json["buildtime"].asInt64();
}

std::string Packet::getVersionRelease() const{
    return version_ + "-" + release_;
}

bool Packet::operator==(const Packet& other) const{
    return name_ == other.name_ and version_ == other.version_ and release_ == other.release_ and arch_ == other.arch_;
}

bool Packet::operator!=(const Packet& other) const{
    return (*this == other);
}

namespace{

    std::vector<int> parseVersion(const std::string& version) {
    std::vector<int> parts;
    std::stringstream ss(version);
    std::string part;
    
    while (std::getline(ss, part, '.')) {
        try {
            parts.push_back(std::stoi(part));
        } catch (...) {
            parts.push_back(0);
        }
    }
    return parts;
}

}