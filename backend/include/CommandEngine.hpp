#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

#include "commands/Command.hpp"

class CommandEngine{
private:
    std::unordered_map<std::string, std::unique_ptr<Command>> commands;

public:
    void registerCommand(std::unique_ptr<Command> command);

    std::string execute(const std::string& name,const std::vector<std::string>& args) const;
};