#include <iostream>
#include <string>
#include <exception>

#include "CommandEngine.hpp"
#include "CommandParser.hpp"
#include "PortfolioRepository.hpp"
#include "CommandRegistry.hpp"

int main(){
    try{
        PortfolioRepository repository("../data/portfolio.json");

        CommandEngine engine;
        CommandRegistry::registerDefaultCommands(engine, repository);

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