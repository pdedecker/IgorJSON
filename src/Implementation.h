#pragma once

#include <string>
#include <vector>

#include "json.hpp"

using json = nlohmann::json;

template <typename T>
std::string InsertValue(const std::string& object, const std::string& key, const T& val) {
    json obj = json::parse(object);
    obj[key] = val;
    return obj.dump();
}

template <typename T>
T ReadValue(const std::string& object, const std::string& key) {
    json obj = json::parse(object);
    return obj[key].get<T>();
}

