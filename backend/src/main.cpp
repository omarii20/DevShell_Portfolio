#include <iostream>
#include <memory>
#include <string>
#include <exception>

#include "CommandEngine.hpp"
#include "CommandParser.hpp"
#include "PortfolioRepository.hpp"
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

int main(){
    try{
        PortfolioRepository repository("../data/portfolio.json");

        CommandEngine engine;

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

        std::cout << "Welcome to DevShell v1.0\n";
        std::cout << "Type 'help' to see available commands.\n\n";

        std::string input;

        while (true){
            std::cout << "devshell:~$ ";

            if (!std::getline(std::cin, input)){
                break;
            }

            ParsedCommand command = CommandParser::parse(input);

            if (command.name.empty()){
                continue;
            }

            if (command.name == "exit"){
                break;
            }

            std::string output = engine.execute(command.name, command.args);

            std::cout << output << '\n';
        }

        std::cout << "Goodbye!\n";
    }
    catch (const std::exception& e){
        std::cerr << "DevShell error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}