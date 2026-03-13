/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Team
*/

#ifndef TEAM_HPP_
#define TEAM_HPP_

#include <iostream>

class Player;

class Team {
    public:
        Team(std::string name);
        ~Team();


        std::string getName() const;
        // void addPlayer(std::shared_ptr<Player> player);
        // void removePlayer(std::shared_ptr<Player> player);
        // const std::vector<std::shared_ptr<Player>>& getPlayers() const;
    
    protected:
    private:
        std::string _name;
        // std::vector<std::shared_ptr<Player>> _players;
};

#endif /* !TEAM_HPP_ */
