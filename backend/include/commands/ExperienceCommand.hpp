#pragma once

#include "PortfolioCommand.hpp"

class ExperienceCommand : public PortfolioCommand{
private:
    static std::string formatExperience(const nlohmann::json& experience);

public:
    explicit ExperienceCommand(const PortfolioRepository& repository);

    std::string execute(const std::vector<std::string>& args) const override;
};