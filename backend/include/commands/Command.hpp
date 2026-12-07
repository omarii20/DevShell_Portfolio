#pragma once

#include <string>
#include <vector>

class Command{
public:
    virtual ~Command() = default;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
    virtual std::string execute(const std::vector<std::string>& args) const = 0;
};