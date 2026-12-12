#pragma once

#include "Command.hpp"

class CommandEngine;

class HelpCommand : public Command{
private:
    const CommandEngine& engine;

public:
    explicit HelpCommand(const CommandEngine& engine);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};