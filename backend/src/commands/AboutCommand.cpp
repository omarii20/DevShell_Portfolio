#include "commands/AboutCommand.hpp"
#include <sstream>

AboutCommand::AboutCommand(const PortfolioRepository& repository)
    : repository(repository){
}

std::string AboutCommand::getName() const{
    return "about";
}

std::string AboutCommand::getDescription() const{
    return "Display developer profile information";
}

std::string AboutCommand::execute(const std::vector<std::string>& args) const{
    if (!args.empty()){
        return "Usage: about";
    }

    const auto& profile = repository.getProfile();

    std::ostringstream output;

    output << profile.at("name").get<std::string>() << '\n';
    output << profile.at("title").get<std::string>() << "\n\n";
    output << profile.at("summary").get<std::string>();

    return output.str();
}