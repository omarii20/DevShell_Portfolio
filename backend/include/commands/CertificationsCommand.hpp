#pragma once

#include "PortfolioCommand.hpp"

class CertificationsCommand : public PortfolioCommand{
public:
    explicit CertificationsCommand(const PortfolioRepository& repository);

    std::string execute(const std::vector<std::string>& args) const override;
};