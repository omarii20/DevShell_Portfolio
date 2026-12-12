#include "commands/ProjectsCommand.hpp"
#include <sstream>
#include <algorithm>

ProjectsCommand::ProjectsCommand(const PortfolioRepository& repository)
    : repository(repository){
}

std::string ProjectsCommand::getName() const{
    return "projects";
}

std::string ProjectsCommand::getDescription() const{
    return "Display portfolio projects and project details";
}

std::string ProjectsCommand::formatProject(const nlohmann::json& project){
    std::ostringstream output;

    output << project.at("name").get<std::string>() << '\n';
    output << "ID: " << project.at("id").get<std::string>() << '\n';

    if (project.contains("type")){
        output << "Type: " << project.at("type").get<std::string>() << '\n';
    }

    output << "Featured: "
           << (project.at("featured").get<bool>() ? "Yes" : "No")
           << "\n\n";

    output << project.at("description").get<std::string>() << "\n\n";

    output << "Technologies:\n";

    for (const auto& technology : project.at("technologies")){
        output << "  - " << technology.get<std::string>() << '\n';
    }

    output << "\nRepositories:\n";

    for (const auto& repo : project.at("repositories")){
        output << "  " << repo.at("name").get<std::string>()
               << ": " << repo.at("url").get<std::string>() << '\n';
    }

    if (project.contains("website_url") && !project.at("website_url").is_null()){
        output << "\nWebsite: "
               << project.at("website_url").get<std::string>() << '\n';
    }

    return output.str();
}

std::string ProjectsCommand::execute(const std::vector<std::string>& args) const{
    if (args.size() > 1){
        return "Usage: projects [featured|id]";
    }

    const auto& projects = repository.getProjects();

    if (args.empty()){
        std::ostringstream output;

        for (const auto& project : projects){
            output << formatProject(project) << '\n';
        }

        return output.str();
    }

    const std::string& argument = args[0];

    if (argument == "featured"){
        std::ostringstream output;

        for (const auto& project : projects){
            if (project.at("featured").get<bool>()){
                output << formatProject(project) << '\n';
            }
        }

        return output.str();
    }

    auto it = std::find_if(projects.begin(), projects.end(), [&argument](const nlohmann::json& project){
        return project.at("id").get<std::string>() == argument;
    });

    if (it == projects.end()){
        return "Project not found: " + argument;
    }

    return formatProject(*it);
}