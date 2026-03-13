/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Tile
*/

#pragma once
#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include "../../Element/ElementFactory/ElementFactory.hpp"
#include "../../Utils/Enums.hpp"
#include "../../Entity/IEntity.hpp"
#include "../../Entity/Player/Player.hpp"

class Tile {
    public:
        Tile();
        ~Tile();
        void setupSprite(sf::Texture& texture, int tileSize, float scale);
        
        void addElement(const std::shared_ptr<IElement> element);
        void removeElement();
        
        void addEntities(const std::shared_ptr<IEntity> entities);
        void removeEntity(const std::shared_ptr<IEntity>& entity);
        
        sf::Sprite getSprite() const;
        std::vector<std::shared_ptr<IEntity>> getEntities() const;
        std::vector<std::shared_ptr<IElement>> getElements() const;
        int getNbElements(ElementType type);
        
        void setEntitiesPos();
        void setTileType(TileType type);
        void setNbElements(ElementType type, int nb);
        void setSpritePosition(float x, float y);

        void selectTile();
        void unselectTile();
        bool isSelected();
    
        std::shared_ptr<IElement> createElement(ElementType type);
        ElementFactory& getElemFactory();

    private:
        std::vector<std::shared_ptr<IElement>> _elements;
        ElementFactory _elemFactory;
        sf::Sprite _sprite;
        sf::Vector2f _playerPosition;
        std::vector<std::shared_ptr<IEntity>> _entities;
        bool _isSelected;
        std::map<ElementType, int> _nbElements;
        int _tileSize;
        TileType _type;
};
