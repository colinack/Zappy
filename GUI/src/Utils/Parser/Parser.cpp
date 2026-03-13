/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Parser
*/

#include "Parser.hpp"

Utils::Parser::ErrorParsing::ErrorParsing(Utils::ErrorType type) : Error(type) {}

Utils::Parser::ErrorParsing::~ErrorParsing() {}

bool Utils::Parser::argumentHandler(int ac, char **av) {
    std::vector<std::string> arguments(av, av + ac);
    bool p = false;
    bool m = false;

    try {
        for (int i = 1; i < ac; i++) {
            if (arguments[i] == "-help") {
                Utils::Writter::helpDisplay();
                exit(0);
            }
        }
        if (ac == 2){
            std::string tmp = av[1];
            if (tmp == "-sfml")
                return true;
        }
        if (ac != 5)
            return false;
        for (int i = 1; i < ac; i += 2) {
            std::string str(arguments[i]);

            if (str == "-p" && i + 1 <= ac) {
                std::string port(arguments[i + 1]);
                checkPort(port);
                p = true;
                continue;
            }
            if (str == "-h" && i + 1 <= ac) {
                std::string machine(arguments[i + 1]);
                checkMachine(machine);
                m = true;
                continue;
            }
        }
        if (p && m)
            return true;
        return false;
    } catch (ErrorParsing::Error &e) {
        Writter::helpDisplay();
        throw e;
    }
}

void Utils::Parser::checkPort(std::string port) {
    int value = std::stoi(port);
    if (value < MIN_PORT || value > MAX_PORT)
        throw ErrorParsing(Utils::ErrorType::INVALID_PORT);
}

void Utils::Parser::checkMachine(std::string machine) {
    std::regex pattern("^[a-zA-Z0-9.]+$");
    if (!std::regex_match(machine, pattern))
        throw ErrorParsing(Utils::ErrorType::INVALID_MACHINE);
}
