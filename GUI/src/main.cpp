/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** main
*/

#include "Utils/Parser/Parser.hpp"
#include "Core/Core.hpp"
#include "stdlib.h"

int main(int ac, char **av) {
    try {
        if (!Utils::Parser::argumentHandler(ac, av)) {
            Utils::Writter::helpDisplay();
            throw Utils::Parser::ErrorParsing(Utils::INVALID_ARGUMENTS);
        }
        if (ac == 2){
            std::string tmp = av[1];
            if (tmp == "-sfml"){
                Core core;
                core.getGraphical().setState(GameState::MENU);
                core.run();
            }
        } else {
            Core core(atoi(av[2]), av[4]);
            core.getGraphical().setState(GameState::GAME);
            core.run();
        }
    } catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 84;
    }
}
