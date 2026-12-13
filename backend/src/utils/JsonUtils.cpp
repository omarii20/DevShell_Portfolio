#include "utils/JsonUtils.hpp"
#include <algorithm>

namespace JsonUtils{

    nlohmann::json::const_iterator findById(const nlohmann::json& items, const std::string& id){
        return std::find_if(items.begin(), items.end(), [&id](const nlohmann::json& item){
            return item.at("id").get<std::string>() == id;
        });
    }

}