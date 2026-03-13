/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Egg
*/

#include "Egg.hpp"

Egg::Egg(std::string id, int x, int y, std::string playerId)
    : AEntity (id, x, y, 1), _playerId(playerId) {
    _eggTexture = &TextureFactory::getInstance().getTexture("egg");
    _scale = 2;
    _spriteSize = _eggTexture->getSize().x * _scale;
}

const std::string &Egg::getPlayerId() const {
    return _playerId;
}

bool Egg::isPlayer(){
    return false;
}

bool Egg::isEgg(){
    return true;
}

void Egg::setupSprite()
{
    _sprite.setTexture(*_eggTexture);
    _sprite.setOrigin(_sprite.getLocalBounds().width/2, _sprite.getLocalBounds().height);
    _sprite.setScale({_scale, _scale});
}

void Egg::setSpritePosition(float tilePosX, float tilePosY, TileType type)
{
    float offsetY = 20.f;

    if (type == TileType::GRASS_HALF || type == TileType::GRASS_HALF_ROCKS)
        offsetY = 40.f;
    _sprite.setPosition(tilePosX, tilePosY + offsetY);
}
