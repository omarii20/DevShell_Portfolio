#include "commands/ExperienceCommand.hpp"
#include <sstream>
#include <algorithm>

ExperienceCommand::ExperienceCommand(const PortfolioRepository& repository)
    : repository(repository){
}

std::string ExperienceCommand::getName() const{
    return "experience";
}

std::string ExperienceCommand::getDescription() const{
    return "Display professional work experience";
}

std::string ExperienceCommand::formatExperience(const nlohmann::json& experience){
    std::ostringstream output;

    output << experience.at("title").get<std::string>() << '\n';

    if (experience.contains("company")){
        output << "Company: " << experience.at("company").get<std::string>() << '\n';
    }

    output << "Period: "
           << experience.at("start_date").get<std::string>()
           << " - "
           << experience.at("end_date").get<std::string>()
           << "\n\n";

    output << "Responsibilities:\n";

    for (const auto& responsibility : experience.at("responsibilities")){
        output << "  - " << responsibility.get<std::string>() << '\n';
    }

    return output.str();
}

std::string ExperienceCommand::execute(const std::vector<std::string>& args) const{
    if (args.size() > 1){
        return "Usage: experience [id]";
    }

    const auto& experiences = repository.getExperience();

    if (args.empty()){
        std::ostringstream output;

        for (const auto& experience : experiences){
            output << formatExperience(experience) << '\n';
        }

        return output.str();
    }

    const std::string& argument = args[0];

    auto it = std::find_if(experiences.begin(), experiences.end(), [&argument](const nlohmann::json& experience){
        const std::string id = experience.at("id").get<std::string>();
        const bool match = id == argument;

        return match;
    });

    if (it == experiences.end()){
        return "Experience not found: " + argument;
    }

    return formatExperience(*it);
}