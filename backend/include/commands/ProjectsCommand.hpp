#pragma once

#include "PortfolioCommand.hpp"

class ProjectsCommand : public PortfolioCommand{
private:
    static std::string formatProject(const nlohmann::json& project);

public:
    explicit ProjectsCommand(const PortfolioRepository& repository);

    std::string execute(const std::vector<std::string>& args) const override;
};