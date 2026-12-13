#pragma once

#include "PortfolioCommand.hpp"

class SkillsCommand : public PortfolioCommand{
private:
    static std::string formatCategory(const std::string& category, const nlohmann::json& technologies);

public:
    explicit SkillsCommand(const PortfolioRepository& repository);

    std::string execute(const std::vector<std::string>& args) const override;
};