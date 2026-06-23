#include "PackageRepository.hpp"

#include "JsonUtils.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
std::string ReadRequiredString(const nlohmann::json &object, const std::string &field, std::size_t index) {
    if (!object.contains(field) || !object[field].is_string()) {
        throw std::runtime_error("apps[" + std::to_string(index) + "]." + field + " must be a string");
    }

    return object[field].get<std::string>();
}
} // namespace

std::vector<Package> LoadPackagesFromJson(const std::string &path) {
    auto data = LoadJsonFile(path);

    if (!data.contains("apps") || !data["apps"].is_array()) {
        throw std::runtime_error(path + " must contain an 'apps' array");
    }

    std::vector<Package> packages;

    std::size_t index = 0;

    for (const auto &app : data["apps"]) {
        if (!app.is_object()) {
            throw std::runtime_error("apps[" + std::to_string(index) + "] must be an object");
        }

        packages.push_back({
            ReadRequiredString(app, "id", index),
            ReadRequiredString(app, "name", index),
            ReadRequiredString(app, "path", index),
            ReadRequiredString(app, "args", index),
        });

        ++index;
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
