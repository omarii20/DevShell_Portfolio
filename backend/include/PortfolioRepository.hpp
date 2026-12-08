#pragma once

#include <string>
#include <nlohmann/json.hpp>

class PortfolioRepository{
private:
    nlohmann::json data;

public:
    explicit PortfolioRepository(const std::string& filePath);

    const nlohmann::json& getProfile() const;
    const nlohmann::json& getSkills() const;
    const nlohmann::json& getProjects() const;
    const nlohmann::json& getExperience() const;
    const nlohmann::json& getEducation() const;
    const nlohmann::json& getCertifications() const;
    const nlohmann::json& getLanguages() const;
    const nlohmann::json& getContact() const;
    const nlohmann::json& getResume() const;
};