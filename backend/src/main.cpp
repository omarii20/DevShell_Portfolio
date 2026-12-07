#include <iostream>
#include <memory>
#include <string>

#include "CommandEngine.hpp"
#include "CommandParser.hpp"
#include "commands/HelpCommand.hpp"

int main(){
    CommandEngine engine;

    engine.registerCommand(std::make_unique<HelpCommand>());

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

    return 0;
}