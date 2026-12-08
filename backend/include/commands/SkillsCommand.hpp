#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class SkillsCommand : public Command{
private:
    const PortfolioRepository& repository;

    static std::string formatCategory(const std::string& category, const nlohmann::json& technologies);

public:
    explicit SkillsCommand(const PortfolioRepository& repository);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};