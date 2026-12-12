#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class AboutCommand : public Command{
private:
    const PortfolioRepository& repository;

public:
    explicit AboutCommand(const PortfolioRepository& repository);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};