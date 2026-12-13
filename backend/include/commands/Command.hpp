#pragma once

#include <string>
#include <vector>

class Command{
private:
    std::string name;
    std::string description;

protected:
    Command(const std::string& name, const std::string& description)
        : name(name), description(description){
    }

public:
    virtual ~Command() = default;

    std::string getName() const{
        return name;
    }

    std::string getDescription() const{
        return description;
    }

    virtual std::string execute(const std::vector<std::string>& args) const = 0;
};