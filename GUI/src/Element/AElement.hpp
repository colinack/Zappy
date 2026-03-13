/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** AElement
*/

#pragma once

#include "IElement.hpp"

class AElement : public IElement{
    public:
        AElement();
        ~AElement();
        int getSize() const;
        void rotateElem() override;
        sf::Sprite getSprite() const override;
        sf::Vector2f setRandPosition(sf::Vector2f tilePosition, float width, float height) override;
        void setupSprite() override;
        void setElementPosition(sf::Vector2f pos, TileType type) override;
        ElementType getType() const override;

    protected:
        int _size;
        const sf::Texture* _texture;
        sf::Sprite _sprite;
        float _scale;
        ElementType _type;
};
