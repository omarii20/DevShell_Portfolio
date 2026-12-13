#pragma once

#include "PortfolioCommand.hpp"

class EducationCommand : public PortfolioCommand{
public:
    explicit EducationCommand(const PortfolioRepository& repository);

    std::string execute(const std::vector<std::string>& args) const override;
};