#include "commands/CertificationsCommand.hpp"
#include <sstream>

CertificationsCommand::CertificationsCommand(const PortfolioRepository& repository)
    : PortfolioCommand(repository, "certifications", "Display professional certifications and training"){
}

std::string CertificationsCommand::execute(const std::vector<std::string>& args) const{
    if (!args.empty()){
        return "Usage: certifications";
    }

    const auto& certifications = repository.getCertifications();

    std::ostringstream output;

    for (const auto& certification : certifications){
        output << certification.at("name").get<std::string>() << '\n';

        if (certification.contains("institution")){
            output << "Institution: " << certification.at("institution").get<std::string>() << '\n';
        }

        if (certification.contains("hours")){
            output << "Duration: " << certification.at("hours").get<int>() << " hours\n";
        }

        output << '\n';
    }

    return output.str();
}