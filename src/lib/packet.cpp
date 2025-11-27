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

std::string Packet::getVersionRelease() const {
    return version_ + "-" + release_;
}