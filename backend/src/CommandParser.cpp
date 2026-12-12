#include "CommandParser.hpp"

#include <sstream>

ParsedCommand CommandParser::parse(const std::string& input){
    ParsedCommand result;
    std::istringstream stream(input);

    stream >> result.name;

    std::string arg;

    while (stream >> arg){
        result.args.push_back(arg);
    }

    return result;
}