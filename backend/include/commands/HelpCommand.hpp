#pragma once

#include "Command.hpp"

class HelpCommand : public Command{
public:
    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};