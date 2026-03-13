/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Map
*/

#pragma once
#include "Tile/Tile.hpp"
#include "../Utils/PerlinNoise/PerlinNoise.hpp"
#include "Background/Background.hpp"
#include <iostream>
#include <stdexcept>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class Map {
    public:
        Map();
        ~Map();
        std::vector<std::vector<Tile>>& getMap();
        Tile& getTiles(int x, int y);
        Background& getBackground();
        void setTiles(int y, int x, const Tile& tile);
        int getWidth() const;
        int getTileSize() const;
        int getHeight() const;
        float getTileScale() const;
        void setMapSize(int width, int height);
        void setupMap(int height, int width, sf::Vector2f mapCameraCenter);
        TileType getTileTypeFromNoise(float noise) const;

    private:
        std::vector<std::vector<Tile>> _tiles;
        Background _background;
        int _width;
        int _height;
        int _tileSize;
        float _tileScale;
        std::map<TileType, sf::Texture> _tilesTexture;
};
