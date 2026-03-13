/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** AElement
*/

#include "AElement.hpp"

AElement::AElement() : _size(32), _scale(2.f)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

AElement::~AElement()
{
}

int AElement::getSize() const {return _size;}

void AElement::rotateElem()
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 360);
    int angle = dist(rng);
    _sprite.setRotation(static_cast<float>(angle));
}

sf::Sprite AElement::getSprite() const
{
    return _sprite;
}

void AElement::setupSprite(){
    _sprite.setTexture(*_texture);
    _sprite.setOrigin(_sprite.getLocalBounds().width/2, _sprite.getLocalBounds().height/2);
    _sprite.setScale(_scale, _scale);
    rotateElem();
}

void AElement::setElementPosition(sf::Vector2f pos, TileType type){
    float offsetY = 0.f; 
    float offsetX = 0.f;
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 4);
    int random = dist(rng);

    if (random == 1){
        offsetX = 0.f; 
        offsetY = 15.f;
    } else if (random == 2){
        offsetX = 25.f;
        offsetY = 0.f;
    } else if (random == 3){
        offsetX = 0.f;
        offsetY = -25.f;
    } else {
        offsetX = -30;
        offsetY = 0.f;
    }

    if (type == TileType::GRASS_HALF || type == TileType::GRASS_HALF_ROCKS)
        offsetY += 40.f;
    _sprite.setPosition(pos.x + offsetX, pos.y + offsetY);
}

sf::Vector2f AElement::setRandPosition(sf::Vector2f tileCenter, float tileWidth, float tileHeight)
{
    float rx = static_cast<float>(rand()) / RAND_MAX - 0.5f; // [-0.5, 0.5]
    float ry = static_cast<float>(rand()) / RAND_MAX - 0.5f; // [-0.5, 0.5]

    float x = tileCenter.x + (rx - ry) * (tileWidth / 2.f);
    float y = tileCenter.y + (rx + ry) * (tileHeight / 4.f); // attention : division différente car l'axe y est plus court

    return {x, y};
}


ElementType AElement::getType() const {
    return _type;
} 

// 0;15
// 25;0
// 0;25
// 0;30