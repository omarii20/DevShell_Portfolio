#include "CommandEngine.hpp"

#include <utility>
#include <stdexcept>

void CommandEngine::registerCommand(std::unique_ptr<Command> command){
    if (!command){
        throw std::invalid_argument("Command cannot be null");
    }

    std::string name = command->getName();

    if (commands.contains(name)){
        throw std::invalid_argument("Command already registered: " + name);
    }

    commands.emplace(name, std::move(command));
}

std::string CommandEngine::execute( const std::string& name, const std::vector<std::string>& args) const{
    auto it = commands.find(name);

    if (it == commands.end()){
        return "Command not found: " + name;
    }

    return it->second->execute(args);
}