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

bool Packet::compareDate(const Packet& other) const{
    if (version_ != other.version_) {
        return compareVersions(version_, other.version_);
    }
    return compareReleases(release_, other.release_);
}



    bool Packet::compareVersions(const std::string& v1, const std::string& v2) const{
    std::vector<int> parts1 = parseVersion(v1);
    std::vector<int> parts2 = parseVersion(v2);
    
    for (size_t i = 0; i < std::max(parts1.size(), parts2.size()); ++i) {
        int num1 = (i < parts1.size()) ? parts1[i] : 0;
        int num2 = (i < parts2.size()) ? parts2[i] : 0;
        
        if (num1 != num2) {
            return num1 > num2;
        }
    }
    return false;
}

    std::vector<int> Packet::parseVersion(const std::string& version) const{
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

bool Packet::compareReleases(const std::string& r1, const std::string& r2) const{
    int num1 = extractReleaseNumber(r1);
    int num2 = extractReleaseNumber(r2);
    return num1 > num2;
}

int Packet::extractReleaseNumber(const std::string& release) const{
    if (release.length() >= 4 && release.substr(0, 3) == "alt") {
        try {
            return std::stoi(release.substr(3));
        } catch (...) {
            return 0;
        }
    }
    return 0;
}

    