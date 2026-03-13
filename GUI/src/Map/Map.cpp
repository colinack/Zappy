/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Map
*/

#include "Map.hpp"

Map::Map()
{
    _tileScale = 0.5;
    _tileSize = 256 * _tileScale;

    std::map<TileType, std::string> textureFiles = {
        {TileType::GRASS_FULL, "./GUI/Assets/Images/tile1grass.png"},
        {TileType::GRASS_FULL_ROCKS, "./GUI/Assets/Images/tile1grass2.png"},
        {TileType::GRASS_HALF,  "./GUI/Assets/Images/tile05grass.png"},
        {TileType::GRASS_HALF_ROCKS,   "./GUI/Assets/Images/tile05grass2.png"},
    };
    for (const auto& [type, path] : textureFiles) {
        sf::Texture texture;
        texture.loadFromFile(path);
        _tilesTexture[type] = std::move(texture);
    }
}

Map::~Map()
{
}

void Map::setMapSize(int width, int height)
{
    _width = width;
    _height = height;
    _tiles.resize(height);
    for (int y = 0; y < height; ++y)
        _tiles[y].resize(width);
}

std::vector<std::vector<Tile>>& Map::getMap() {return _tiles;}

Tile& Map::getTiles(int x, int y)
{
    if (x < 0 || y < 0 || x >= _width || y >= _height)
        throw std::out_of_range("Invalid coordinates");
    return _tiles[y][x];
}

void Map::setTiles(int y, int x, const Tile& tile)
{
    if (x < 0 || y < 0 || x >= _width || y >= _height)
        throw std::out_of_range("Invalid coordinates");
    _tiles[x][y] = tile;
}

int Map::getWidth() const {return _width;}

int Map::getHeight() const {return _height;}

int Map::getTileSize() const {return _tileSize;}

Background& Map::getBackground() {return _background;}

TileType Map::getTileTypeFromNoise(float noise) const
{
    if (noise < 0.25f) return TileType::GRASS_HALF;
    if (noise < 0.5f) return TileType::GRASS_HALF_ROCKS;
    if (noise < 0.75f) return TileType::GRASS_FULL;
    return TileType::GRASS_FULL_ROCKS;
}


float Map::getTileScale() const {return _tileScale;}

void Map::setupMap(int height, int width, sf::Vector2f mapCameraCenter)
{
    float startX = mapCameraCenter.x;
    float startY = mapCameraCenter.y - ((_width + _height) * _tileSize) / 4.f;

    PerlinNoise perlin(static_cast<unsigned int>(std::time(nullptr)));
    float scale = 0.1f;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float noise = perlin.noise(x * scale, y * scale);
            noise = (noise + 1.0f) / 2.0f;

            TileType type = getTileTypeFromNoise(noise);
            _tiles[y][x].setTileType(type);
            _tiles[y][x].setupSprite(_tilesTexture[type], _tileSize, _tileScale);
            float isoX = (x - y) * (_tileSize / 2.f);
            float isoY = (x + y) * (_tileSize / 4.f);
            _tiles[y][x].setSpritePosition(startX + isoX, startY + isoY);
        }
    }
    _background.setupBackground();
}
