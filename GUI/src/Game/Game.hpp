/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Game
*/

#pragma once
#include "../Map/Map.hpp"
#include "../GameInfo/GameInfo.hpp"
#include "../Entity/Player/Player.hpp"
#include "../Entity/Egg/Egg.hpp"
#include <vector>

class Game {
    public:
        Game();
        ~Game();

        // map
        Map& getMap();
        int getMapHeight() const;
        int getMapWidth() const;
        int getMapPixelHeight() const;
        int getMapPixelWidth() const;

        GameInfo& getMapInfo();

    private:
        int _mapWidth;
        int _mapHeight;
        int _numSlotsPlayers;
        Map _map;
        GameInfo _gameInfo;
};
