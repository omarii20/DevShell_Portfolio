#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class ResumeCommand : public Command{
private:
    const PortfolioRepository& repository;

public:
    explicit ResumeCommand(const PortfolioRepository& repository);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};