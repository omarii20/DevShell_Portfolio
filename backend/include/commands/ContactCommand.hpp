#pragma once

#include "PortfolioCommand.hpp"

class ContactCommand : public PortfolioCommand{
public:
    explicit ContactCommand(const PortfolioRepository& repository);

    std::string execute(const std::vector<std::string>& args) const override;
};