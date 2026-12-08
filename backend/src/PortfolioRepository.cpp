#include "PortfolioRepository.hpp"
#include <fstream>
#include <stdexcept>

PortfolioRepository::PortfolioRepository(const std::string& filePath){
    std::ifstream file(filePath);

    if (!file.is_open()){
        throw std::runtime_error("Failed to open portfolio file: " + filePath);
    }

    try{
        file >> data;
    }
    catch (const nlohmann::json::parse_error& e){
        throw std::runtime_error("Failed to parse portfolio JSON: " + std::string(e.what()));
    }
}

const nlohmann::json& PortfolioRepository::getProfile() const{
    return data.at("profile");
}

const nlohmann::json& PortfolioRepository::getSkills() const{
    return data.at("skills");
}

const nlohmann::json& PortfolioRepository::getProjects() const{
    return data.at("projects");
}

const nlohmann::json& PortfolioRepository::getExperience() const{
    return data.at("experience");
}

const nlohmann::json& PortfolioRepository::getEducation() const{
    return data.at("education");
}

const nlohmann::json& PortfolioRepository::getCertifications() const{
    return data.at("certifications");
}

const nlohmann::json& PortfolioRepository::getLanguages() const{
    return data.at("languages");
}

const nlohmann::json& PortfolioRepository::getContact() const{
    return data.at("contact");
}

const nlohmann::json& PortfolioRepository::getResume() const{
    return data.at("resume");
}