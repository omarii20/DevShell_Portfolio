#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class ProjectsCommand : public Command{
private:
    const PortfolioRepository& repository;

    static std::string formatProject(const nlohmann::json& project);

public:
    explicit ProjectsCommand(const PortfolioRepository& repository);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};