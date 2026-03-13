/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** AEntity
*/

#include "AEntity.hpp"

AEntity::AEntity() {
}

AEntity::AEntity(std::string id, int x, int y, int orientation) 
    : _id(id) {
        _state = EntityState::ALIVE;
        setPosition(x, y);
        setDirectionFromInt(orientation);
}

std::pair<int, int> AEntity::getPosition() const {
    return _position;
}

void AEntity::setPosition(int x, int y){
    _position.first = x;
    _position.second = y;
}

Animation& AEntity::getAnimation(){
    return _animation;
}

int AEntity::getSpriteSize() const {
    return _spriteSize;
}

std::string AEntity::getId() const {
    return _id;
}

void AEntity::setDirection(Direction direction) {
    _direction = direction;
}

void AEntity::setDirectionFromInt(int direction) {
    _direction = static_cast<Direction>(direction);
}

sf::Sprite& AEntity::getSprite() {
    return _sprite;
}

void AEntity::setState(EntityState state){
    _state = state;
}

EntityState AEntity::getState() const{
    return _state;
}