#pragma once

#include "Command.hpp"
#include "PortfolioRepository.hpp"

class PortfolioCommand : public Command{
protected:
    const PortfolioRepository& repository;

    PortfolioCommand(const PortfolioRepository& repository, const std::string& name, const std::string& description)
        : Command(name, description), repository(repository){
    }
};