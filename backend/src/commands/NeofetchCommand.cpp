#include <sstream>
#include <iomanip>
#include <algorithm>

#include "commands/NeofetchCommand.hpp"

NeofetchCommand::NeofetchCommand(const PortfolioRepository& repository)
    : repository(repository){
}

std::string NeofetchCommand::getName() const{
    return "neofetch";
}

std::string NeofetchCommand::getDescription() const{
    return "Display developer information and DevShell ASCII art";
}

std::vector<std::string> NeofetchCommand::splitLines(const std::string& text){
    std::vector<std::string> lines;
    std::istringstream stream(text);
    std::string line;

    while (std::getline(stream, line)){
        lines.push_back(line);
    }

    return lines;
}

std::string NeofetchCommand::execute(const std::vector<std::string>& args) const{
    if (!args.empty()){
        return "Usage: neofetch";
    }

    const std::string logo = R"(   __________________
  /                  \
 |   >_               |
 |                    |
  \__________________/
       D E V S H E L L
)";

    const auto& profile = repository.getProfile();
    const auto& skills = repository.getSkills();
    const auto& projects = repository.getProjects();

    std::ostringstream info;
    std::ostringstream output;

    info << std::left;

    info << std::setw(15) << "Name:"
        << profile.at("name").get<std::string>() << '\n';

    info << std::setw(15) << "Role:"
        << profile.at("title").get<std::string>() << '\n';

    info << std::setw(15) << "Focus:"
        << profile.at("focus").get<std::string>() << '\n';

    info << std::setw(15) << "Programming:";

    const auto& languages = skills.at("programming");

    for (std::size_t i = 0; i < languages.size(); ++i){
        info << languages.at(i).get<std::string>();

        if (i + 1 < languages.size()){
            info << ", ";
        }
    }

    info << '\n';

    info << std::setw(15) << "Projects:"
        << projects.size() << '\n';

    info << std::setw(15) << "Shell:"
        << "DevShell v1.0";


    // Split the logo and info into lines for side-by-side display
    const auto logoLines = splitLines(logo);
    const auto infoLines = splitLines(info.str());

    const std::size_t rows = std::max(logoLines.size(), infoLines.size());

    const std::size_t logoOffset = (rows - logoLines.size()) / 2;
    const std::size_t infoOffset = (rows - infoLines.size()) / 2;

    output << '\n';
    output << std::left;

    for (std::size_t i = 0; i < rows; ++i){
        const std::string leftLine =
            (i >= logoOffset && i - logoOffset < logoLines.size())
            ? logoLines[i - logoOffset] : "";

        const std::string rightLine =
            (i >= infoOffset && i - infoOffset < infoLines.size())
            ? infoLines[i - infoOffset] : "";

        output << std::setw(28) << leftLine
            << rightLine << '\n';
    }

    output << '\n';

    output << "For more information:\n";
    output << "  about      - Learn more about me\n";
    output << "  skills     - Explore my technical skills\n";
    output << "  projects   - View my projects\n";
    output << "  experience - View my professional experience\n";
    output << "  contact    - Get in touch\n";
    output << "  resume     - Download my CV\n";
    output << "  help       - View all available commands\n";

    return output.str();
}

