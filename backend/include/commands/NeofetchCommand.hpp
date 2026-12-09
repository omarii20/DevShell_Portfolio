#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class NeofetchCommand : public Command{
private:
    const PortfolioRepository& repository;
    static std::vector<std::string> splitLines(const std::string& text);

public:
    explicit NeofetchCommand(const PortfolioRepository& repository);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};