#pragma once

#include "PortfolioCommand.hpp"

class ResumeCommand : public PortfolioCommand{
public:
    explicit ResumeCommand(const PortfolioRepository& repository);

    std::string execute(const std::vector<std::string>& args) const override;
};