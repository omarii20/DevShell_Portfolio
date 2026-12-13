#pragma once

#include "PortfolioCommand.hpp"

class AboutCommand : public PortfolioCommand{
public:
    explicit AboutCommand(const PortfolioRepository& repository);

    std::string execute(const std::vector<std::string>& args) const override;
};