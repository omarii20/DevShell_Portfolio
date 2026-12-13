#pragma once

#include <string>
#include <nlohmann/json.hpp>

namespace JsonUtils{
    nlohmann::json::const_iterator findById(const nlohmann::json& items, const std::string& id);
}