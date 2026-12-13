#include <sstream>

#include "commands/HelpCommand.hpp"
#include "CommandEngine.hpp"
#include "utils/FormatUtils.hpp"

HelpCommand::HelpCommand(const CommandEngine& engine)
    : Command("help", "Display available commands"), engine(engine){
}

std::string HelpCommand::execute(const std::vector<std::string>& args) const{
    if (!args.empty()){
        return "Usage: help";
    }

    const auto availableCommands = engine.getAvailableCommands();

    std::ostringstream output;

    output << "Available commands:\n\n";
    output << std::left;

    output << FormatUtils::formatCommandList(availableCommands);

    return output.str();
}