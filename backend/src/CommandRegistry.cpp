#include "CommandRegistry.hpp"
#include "CommandEngine.hpp"
#include "PortfolioRepository.hpp"
#include <memory>

#include "commands/HelpCommand.hpp"
#include "commands/AboutCommand.hpp"
#include "commands/SkillsCommand.hpp"
#include "commands/ProjectsCommand.hpp"
#include "commands/ExperienceCommand.hpp"
#include "commands/ContactCommand.hpp"
#include "commands/ResumeCommand.hpp"
#include "commands/NeofetchCommand.hpp"
#include "commands/EducationCommand.hpp"
#include "commands/CertificationsCommand.hpp"

namespace CommandRegistry{
    void registerDefaultCommands(CommandEngine& engine, const PortfolioRepository& repository){
        engine.registerCommand(std::make_unique<HelpCommand>(engine));
        engine.registerCommand(std::make_unique<AboutCommand>(repository));
        engine.registerCommand(std::make_unique<SkillsCommand>(repository));
        engine.registerCommand(std::make_unique<ProjectsCommand>(repository));
        engine.registerCommand(std::make_unique<ExperienceCommand>(repository));
        engine.registerCommand(std::make_unique<ContactCommand>(repository));
        engine.registerCommand(std::make_unique<ResumeCommand>(repository));
        engine.registerCommand(std::make_unique<NeofetchCommand>(repository, engine));
        engine.registerCommand(std::make_unique<EducationCommand>(repository));
        engine.registerCommand(std::make_unique<CertificationsCommand>(repository));
    }
}