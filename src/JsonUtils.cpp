#include "JsonUtils.hpp"

#include <fstream>
#include <stdexcept>

nlohmann::json LoadJsonFile(const std::string &path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open " + path);
    }

    nlohmann::json data;
    file >> data;

    return data;
}
