#pragma once

#include <string>
#include <vector>

struct ParsedCommand{
    std::string name;
    std::vector<std::string> args;
};

class CommandParser{
public:
    static ParsedCommand parse(const std::string& input);
};