/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Team
*/

#include "Team.hpp"
#include "../Player/Player.hpp"

Team::Team(std::string name) 
    : _name(name) {
}

Team::~Team()
{
}

std::string Team::getName() const {
    return _name;
}

// void Team::addPlayer(std::shared_ptr<Player> player) {
//     auto it = std::find(_players.begin(), _players.end(), player);

//     if (it == _players.end()) {
//         _players.push_back(player);
//     }
// }

// void Team::removePlayer(std::shared_ptr<Player> player) {
//     auto it = std::find(_players.begin(), _players.end(), player);

//     if (it != _players.end()) {
//         _players.erase(it);
//     }
// }

// const std::vector<std::shared_ptr<Player>> &Team::getPlayers() const {
//     return _players;
// }