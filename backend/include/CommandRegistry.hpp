#pragma once

class CommandEngine;
class PortfolioRepository;

namespace CommandRegistry{
    void registerDefaultCommands(CommandEngine& engine, const PortfolioRepository& repository);
}