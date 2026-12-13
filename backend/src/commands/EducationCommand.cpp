#include "commands/EducationCommand.hpp"
#include <sstream>

EducationCommand::EducationCommand(const PortfolioRepository& repository)
    : PortfolioCommand(repository, "education", "Display academic education and qualifications"){
}

std::string EducationCommand::execute(const std::vector<std::string>& args) const{
    if (!args.empty()){
        return "Usage: education";
    }

    const auto& education = repository.getEducation();

    std::ostringstream output;

    for (const auto& entry : education){
        output << entry.at("degree").get<std::string>() << '\n';

        if (entry.contains("institution")){
            output << "Institution: " << entry.at("institution").get<std::string>() << '\n';
        }

        output << "Status: " << entry.at("status").get<std::string>() << '\n';

        if (entry.contains("gpa")){
            output << "GPA: " << entry.at("gpa").get<double>();

            if (entry.contains("gpa_max")){
                output << "/" << entry.at("gpa_max").get<double>();
            }

            output << '\n';
        }

        output << '\n';
    }

    return output.str();
}