#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class CommandEngine;

class NeofetchCommand : public Command{
private:
    const PortfolioRepository& repository;
    const CommandEngine& engine;
    
    static std::vector<std::string> splitLines(const std::string& text);

public:
    explicit NeofetchCommand(const PortfolioRepository& repository, const CommandEngine& engine);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};