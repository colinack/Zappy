/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Game
*/

#include "Game.hpp"

Game::Game()
{
    _mapWidth = 42;
    _mapHeight = 42;
}

Game::~Game()
{
}

int Game::getMapWidth() const {return _mapWidth;}

int Game::getMapHeight() const {return _mapHeight;}

int Game::getMapPixelHeight() const {
    return (_mapWidth + _mapHeight) * (_map.getTileSize() / 4.f);
}

int Game::getMapPixelWidth() const {
    return (_mapWidth + _mapHeight) * (_map.getTileSize() / 2.f);
}

Map& Game::getMap() {return _map;}

GameInfo& Game::getMapInfo() {return _gameInfo;}
