/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Tile
*/

#include "Tile.hpp"

Tile::Tile()
{
    _isSelected = false;

    _nbElements = {
        {ElementType::FOOD, 0}, {ElementType::LINEMATE, 0}, {ElementType::DERAUMERE, 0},
        {ElementType::SIBUR, 0}, {ElementType::MENDIANE, 0}, {ElementType::PHIRAS, 0},
        {ElementType::THYSTAME, 0}
    };
}

Tile::~Tile()
{
}

void Tile::setTileType(TileType type) {
    _type = type;
}

int Tile::getNbElements(ElementType type) {
    int nbElement = _nbElements.at(type);

    return nbElement;
}

void Tile::setNbElements(ElementType type, int nb)
{
    _nbElements.at(type) = nb;

    _elements.erase(
        std::remove_if(_elements.begin(), _elements.end(),
            [type](const std::shared_ptr<IElement>& elem) {
                return elem->getType() == type;
            }),
        _elements.end()
    );

    for (int i = 0; i < nb; ++i){
        auto elem = createElement(type);
        elem->setupSprite();
        elem->setElementPosition(_sprite.getPosition(), _type);
        _elements.push_back(elem);
    }
}

std::shared_ptr<IElement> Tile::createElement(ElementType type)
{
    std::shared_ptr<IElement> element;

    switch (type) {
        case ElementType::FOOD:
            return std::make_shared<Food>();
        case ElementType::LINEMATE:
            return std::make_shared<Linemate>();
        case ElementType::DERAUMERE:
            return std::make_shared<Deraumere>();
        case ElementType::SIBUR:
            return std::make_shared<Sibur>();
        case ElementType::MENDIANE:
            return std::make_shared<Mendiane>();
        case ElementType::PHIRAS:
            return std::make_shared<Phiras>();
        case ElementType::THYSTAME:
            return std::make_shared<Thystame>();
    }
    return element;
}

void Tile::selectTile()
{
    _isSelected = true;
    _sprite.setColor(sf::Color::Yellow);
}

void Tile::unselectTile()
{
    _isSelected = false;
    _sprite.setColor(sf::Color::White);
}

bool Tile::isSelected()
{
    return _isSelected;
}

void Tile::addElement(const std::shared_ptr<IElement> element) {
    _elements.push_back(element);
}

void Tile::removeElement() {
    _elements.clear();
}

void Tile::addEntities(const std::shared_ptr<IEntity> entities){
    _entities.push_back(entities);
}

void Tile::removeEntity(const std::shared_ptr<IEntity>& entity) {
    auto it = std::find(_entities.begin(), _entities.end(), entity);
    if (it != _entities.end())
        _entities.erase(it);
}


void Tile::setupSprite(sf::Texture& texture, int tileSize, float scale) {
    _tileSize = tileSize;
    _playerPosition = {static_cast<float>(tileSize/2), 0};
    _sprite.setTexture(texture);
    _sprite.setScale(scale, scale);
    _sprite.setOrigin(_sprite.getLocalBounds().width/2, _sprite.getLocalBounds().height/4);
}

void Tile::setEntitiesPos(){
    for (const auto& entities : _entities)
        entities->setSpritePosition(_sprite.getPosition().x, _sprite.getPosition().y, _type);
}

std::vector<std::shared_ptr<IElement>> Tile::getElements() const {
    return _elements;
}

std::vector<std::shared_ptr<IEntity>> Tile::getEntities() const {
    return _entities;
}

void Tile::setSpritePosition(float x, float y){
    _sprite.setPosition(x, y);
}

sf::Sprite Tile::getSprite() const {return _sprite;}

ElementFactory& Tile::getElemFactory() {return _elemFactory;}
