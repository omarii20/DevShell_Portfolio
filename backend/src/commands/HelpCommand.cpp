#include "commands/HelpCommand.hpp"
#include "CommandEngine.hpp"

std::string HelpCommand::getName() const{
    return "help";
}

std::string HelpCommand::getDescription() const{
    return "Display available commands";
}

HelpCommand::HelpCommand(const CommandEngine& engine)
    : engine(engine){
}

std::string HelpCommand::execute(const std::vector<std::string>& args) const{
    if (!args.empty()){
        return "Usage: help";
    }

    return getName() + " - " + getDescription();
}