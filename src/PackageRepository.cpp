#include "PackageRepository.hpp"

#include "JsonUtils.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

std::vector<Package> LoadPackagesFromJson(const std::string &path) {
    auto data = LoadJsonFile(path);

    std::vector<Package> packages;

    for (const auto &app : data["apps"]) {
        packages.push_back({
            app["id"].get<std::string>(),
            app["name"].get<std::string>(),
            app["path"].get<std::string>(),
            app["args"].get<std::string>(),
        });
    }

    return packages;
}

void PrintPackages(const std::vector<Package> &packages) {
    for (const auto &package : packages) {
        std::cout << package.name << '\n';
    }
}

const Package *FindById(const std::vector<Package> &packages, const std::string &id) {
    for (const auto &package : packages) {
        if (package.id == id) {
            return &package;
        }
    }

    return nullptr;
}

void SaveSelectedPackages(const std::vector<std::string> &ids, const std::string &path) {
    nlohmann::json data;
    data["selected"] = ids;

    std::ofstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open " + path);
    }

    file << data.dump(4);
}

std::vector<std::string> LoadSelectedPackages(const std::string &path) {
    auto data = LoadJsonFile(path);

    if (!data.contains("selected")) {
        throw std::runtime_error(path + " does not contain 'selected'");
    }

    return data["selected"].get<std::vector<std::string>>();
}
