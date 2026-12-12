#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class ContactCommand : public Command{
private:
    const PortfolioRepository& repository;

public:
    explicit ContactCommand(const PortfolioRepository& repository);

    std::string getName() const override;
    std::string getDescription() const override;
    std::string execute(const std::vector<std::string>& args) const override;
};