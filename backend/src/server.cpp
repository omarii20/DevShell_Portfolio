#include <crow.h>
#include <nlohmann/json.hpp>
#include <utility>
#include <string>
#include <iostream>
#include <exception>
#include <algorithm>
#include <cstddef>

#include "CommandEngine.hpp"
#include "CommandParser.hpp"
#include "PortfolioRepository.hpp"
#include "CommandRegistry.hpp"

constexpr std::size_t MAX_BODY_SIZE = 4096;
constexpr std::size_t MAX_COMMAND_SIZE = 256;

static crow::response createResponse(int statusCode, bool success, const std::string& output){
    crow::json::wvalue response;

    response["success"] = success;
    response["output"] = output;

    return crow::response(statusCode, response);
}

int main(){
    try{
        PortfolioRepository repository("../data/portfolio.json");

        CommandEngine engine;
        CommandRegistry::registerDefaultCommands(engine, repository);

        crow::SimpleApp app;

        // Get available terminal commands
        CROW_ROUTE(app, "/api/terminal/commands")
        .methods(crow::HTTPMethod::GET)([&engine](){

            try{
                const auto availableCommands = engine.getAvailableCommands();

                crow::json::wvalue::list commands;

                for (const auto& command : availableCommands){
                    crow::json::wvalue item;

                    item["name"] = command.name;
                    item["description"] = command.description;

                    commands.push_back(std::move(item));
                }

                crow::json::wvalue response;

                response["success"] = true;
                response["commands"] = std::move(commands);

                return crow::response(200, response);
            }
            catch (const std::exception& e){
                std::cerr << "GET commands error: " << e.what() << '\n';

                return createResponse(500, false, "Internal server error");
            }
        });

        // Get portfolio projects
        CROW_ROUTE(app, "/api/portfolio/projects")
        .methods(crow::HTTPMethod::GET)([&repository](){
            try{
                nlohmann::json response = {
                    {"success", true},
                    {"projects", repository.getProjects()}
                };

                crow::response result(200, response.dump());
                result.set_header("Content-Type", "application/json");

                return result;
            }
            catch (const std::exception& e){
                std::cerr << e.what() << '\n';

                return createResponse(500, false, "Failed to retrieve projects");
            }
        });

        // Get portfolio profile
        CROW_ROUTE(app, "/api/portfolio/profile")
        .methods(crow::HTTPMethod::GET)([&repository](){
            try{
                nlohmann::json response = {
                    {"success", true},
                    {"profile", repository.getProfile()}
                };

                crow::response result(200, response.dump());
                result.set_header("Content-Type", "application/json");

                return result;
            }
            catch (const std::exception& e){
                std::cerr << e.what() << '\n';

                return createResponse(500, false, "Failed to retrieve profile");
            }
        });

        // Execute a terminal command
        CROW_ROUTE(app, "/api/terminal/execute")
        .methods(crow::HTTPMethod::POST)([&engine](const crow::request& req){

            try{
                if (req.body.size() > MAX_BODY_SIZE){
                    return createResponse(413, false, "Request body is too large");
                }

                auto body = nlohmann::json::parse(req.body, nullptr, false);

                if (body.is_discarded()){
                    return createResponse(400, false, "Invalid JSON request");
                }

                if (!body.is_object()){
                    return createResponse(400, false, "Expected a JSON object");
                }

                if (!body.contains("command")){
                    return createResponse(400, false, "Missing command field");
                }

                if (!body.at("command").is_string()){
                    return createResponse(400, false, "Command must be a string");
                }

                std::string input = body.at("command").get<std::string>();

                if (input.size() > MAX_COMMAND_SIZE){
                    return createResponse(400, false, "Command is too long");
                }

                ParsedCommand command = CommandParser::parse(input);

                if (command.name.empty()){
                    return createResponse(400, false, "Command cannot be empty");
                }

                const auto availableCommands = engine.getAvailableCommands();

                bool commandExists = std::any_of(
                    availableCommands.begin(),
                    availableCommands.end(),
                    [&command](const CommandInfo& info){
                        return info.name == command.name;
                    }
                );

                if (!commandExists){
                    return createResponse(400, false, "Command not found: " + command.name);
                }

                std::string output = engine.execute(command.name, command.args);

                return createResponse(200, true, output);
            }
            catch (const std::exception& e){
                std::cerr << "Command execution error: " << e.what() << '\n';

                return createResponse(500, false, "Internal server error");
            }
        });

        app.bindaddr("127.0.0.1").port(8080).run();
    }
    catch (const std::exception& e){
        std::cerr << "DevShell server error: " << e.what() << '\n';

        return 1;
    }

    return 0;
}