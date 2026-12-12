#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class ExperienceCommand : public Command{
private:
    const PortfolioRepository& repository;

    static std::string formatExperience(const nlohmann::json& experience);

public:
    explicit ExperienceCommand(const PortfolioRepository& repository);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};