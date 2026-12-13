#pragma once

#include "PortfolioCommand.hpp"

class CommandEngine;

class NeofetchCommand : public PortfolioCommand{
private:
    const CommandEngine& engine;

    static std::vector<std::string> splitLines(const std::string& text);

public:
    explicit NeofetchCommand(const PortfolioRepository& repository, const CommandEngine& engine);

    std::string execute(const std::vector<std::string>& args) const override;
};