#include "commands/SkillsCommand.hpp"
#include <sstream>

SkillsCommand::SkillsCommand(const PortfolioRepository& repository)
    : repository(repository){
}

std::string SkillsCommand::getName() const{
    return "skills";
}

std::string SkillsCommand::getDescription() const{
    return "Display technical skills by category";
}
std::string SkillsCommand::execute(const std::vector<std::string>& args) const{
    if (args.size() > 1){
        return "Usage: skills [category]";
    }

    const auto& skills = repository.getSkills();

    if (args.empty()){
        std::ostringstream output;

        for (const auto& [category, technologies] : skills.items()){
            output << formatCategory(category, technologies) << '\n';
        }

        return output.str();
    }

    const std::string& category = args[0];

    if (!skills.contains(category)){
        return "Unknown skill category: " + category;
    }

    return formatCategory(category, skills.at(category));
}

std::string SkillsCommand::formatCategory(const std::string& category, const nlohmann::json& technologies){
    std::ostringstream output;

    output << category << ":\n";

    for (const auto& technology : technologies){
        output << "  - " << technology.get<std::string>() << '\n';
    }

    return output.str();
}