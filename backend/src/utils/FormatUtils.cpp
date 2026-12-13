#include "utils/FormatUtils.hpp"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <cstddef>

namespace FormatUtils{

    std::string formatCommandList(const std::vector<CommandInfo>& commands){
        if (commands.empty()){
            return "";
        }

        auto longest = std::max_element(commands.begin(), commands.end(), [](const CommandInfo& a, const CommandInfo& b){
            return a.name.size() < b.name.size();
        });

        std::size_t maxWidth = longest->name.size();

        std::ostringstream output;
        output << std::left;

        for (const auto& command : commands){
            output << "  " << std::setw(static_cast<int>(maxWidth)) << command.name
                   << " - " << command.description << '\n';
        }

        return output.str();
    }

}