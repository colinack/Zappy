/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Parser
*/

#pragma once
#include <iostream>
#include <vector>
#include "../Writter/Writter.hpp"
#include "../Enums.hpp"
#include "../Error/Error.hpp"
#include <regex>

namespace Utils {
    class Parser {
        public:
            class ErrorParsing : public Error {
                public:
                    ErrorParsing(Utils::ErrorType type);
                    ~ErrorParsing();
            };
            static bool argumentHandler(int ac, char **av);
            static void checkPort(std::string port);
            static void checkMachine(std::string machine);

        protected:
        private:
    };
}
