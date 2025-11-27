#pragma once

#include <string>
#include <json/json.h>

class Packet {
private:
    std::string name_;
    std::string version_;
    std::string release_;
    std::string arch_;
    std::string disttag_;
    std::string source_;
    int epoch_;
    long buildtime_;

public:
    
    Packet(const Json::Value& json);
    
    const std::string& getName() const { return name_; }
    const std::string& getVersion() const { return version_; }
    const std::string& getRelease() const { return release_; }
    const std::string& getArch() const { return arch_; }
    const std::string& getDisttag() const { return disttag_; }
    const std::string& getSource() const { return source_; }
    int getEpoch() const { return epoch_; }
    long getBuildtime() const { return buildtime_; }

    bool compareDate(const Packet& other) const;
    std::string getVersionRelease() const;

    bool operator==(const Packet& other) const;
    bool operator!=(const Packet& other) const;

    bool compareVersions(const std::string& v1, const std::string& v2) const;
    bool compareReleases(const std::string& r1, const std::string& r2) const;
    std::vector<int> parseVersion(const std::string& version) const;
    int extractReleaseNumber(const std::string& release) const;
};