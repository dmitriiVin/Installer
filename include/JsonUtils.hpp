#pragma once

#include <nlohmann/json.hpp>
#include <string>

nlohmann::json LoadJsonFile(const std::string &path);
