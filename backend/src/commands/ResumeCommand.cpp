#include "commands/ResumeCommand.hpp"
#include <sstream>

ResumeCommand::ResumeCommand(const PortfolioRepository& repository)
    : repository(repository){
}

std::string ResumeCommand::getName() const{
    return "resume";
}

std::string ResumeCommand::getDescription() const{
    return "Display resume download information";
}

std::string ResumeCommand::execute(const std::vector<std::string>& args) const{
    if (!args.empty()){
        return "Usage: resume";
    }

    const auto& resume = repository.getResume();

    std::ostringstream output;

    output << "Resume: " << resume.at("filename").get<std::string>() << '\n';
    output << "Download: " << resume.at("url").get<std::string>();

    return output.str();
}