#include "api.hpp"
#include <curl/curl.h>
#include <stdexcept>
#include <json/json.h>
#include <sstream>


std::vector<Packet> API::getBranchPackages(const std::string& branch) {
    std::string jsonData = downloadFromAPI(branch);
    std::vector<Packet> packages = parseJSON(jsonData);
    
    return packages;
}

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* data) {
    data->append((char*)contents, size * nmemb);
    return size * nmemb;
}

std::string API::downloadFromAPI(const std::string& branch) {
    CURL* curl = curl_easy_init();
    std::string response;
    
    if (!curl) {
        throw std::runtime_error("Failed to initialize CURL");
    }
    
    std::string url = "https://rdb.altlinux.org/api/export/branch_binary_packages/" + branch;
    
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    
    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    
    if (res != CURLE_OK) {
        throw std::runtime_error("CURL request failed: " + std::string(curl_easy_strerror(res)));
    }
    
    return response;
}

std::vector<Packet> API::parseJSON(const std::string& jsonData) {
    Json::CharReaderBuilder readerBuilder;
    Json::Value root;
    std::string errors;
    
    std::istringstream jsonStream(jsonData);

    if (!Json::parseFromStream(readerBuilder, jsonStream, &root, &errors)) {
        throw std::runtime_error("JSON parse error: " + errors);
    }

    Json::Value packagesArray = root["packages"];
    std::vector<Packet> packages;
    
    for (auto& packageJson : packagesArray) {
        packages.emplace_back(packageJson);
    }
    
    return packages;
}