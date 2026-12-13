#pragma once

#include <string>
#include <vector>
#include "CommandInfo.hpp"

namespace FormatUtils{
    std::string formatCommandList(const std::vector<CommandInfo>& commands);
}