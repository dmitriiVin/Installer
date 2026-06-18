#pragma once

#include "Package.hpp"

#include <string>
#include <vector>

std::vector<Package> LoadPackagesFromJson(const std::string &path = "config.json");
void PrintPackages(const std::vector<Package> &packages);
const Package *FindById(const std::vector<Package> &packages, const std::string &id);
void SaveSelectedPackages(const std::vector<std::string> &ids, const std::string &path = "selected.json");
std::vector<std::string> LoadSelectedPackages(const std::string &path = "selected.json");
