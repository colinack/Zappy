/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** IElement
*/

#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <random>
#include "../Graphical/Texture/TextureFactory.hpp"
#include "../Utils/Enums.hpp"

class IElement {
    public:
        IElement() = default;
        virtual ~IElement() = default;
        virtual void rotateElem() = 0;
        virtual sf::Sprite getSprite() const = 0;
        virtual sf::Vector2f setRandPosition(sf::Vector2f tilePosition, float width, float height) = 0;
        virtual void setupSprite() = 0;
        virtual void setElementPosition(sf::Vector2f pos, TileType type) = 0;
        virtual ElementType getType() const = 0;
};
