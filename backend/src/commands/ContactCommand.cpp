#include "commands/ContactCommand.hpp"
#include <sstream>

ContactCommand::ContactCommand(const PortfolioRepository& repository)
    : repository(repository){
}

std::string ContactCommand::getName() const{
    return "contact";
}

std::string ContactCommand::getDescription() const{
    return "Display contact information";
}

std::string ContactCommand::execute(const std::vector<std::string>& args) const{
    if (!args.empty()){
        return "Usage: contact";
    }

    const auto& contact = repository.getContact();

    std::ostringstream output;

    output << "Email: " << contact.at("email").get<std::string>() << '\n';
    output << "Phone: " << contact.at("phone").get<std::string>() << '\n';
    output << "GitHub: " << contact.at("github").get<std::string>() << '\n';
    output << "LinkedIn: " << contact.at("linkedin").get<std::string>();

    return output.str();
}