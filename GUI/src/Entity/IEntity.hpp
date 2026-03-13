/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** IEntity
*/

#pragma once

#include <memory>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <random>
#include "../Utils/Enums.hpp"
#include "../Graphical/Animation/Animation.hpp"
#include "../Graphical/Texture/TextureFactory.hpp"

class IEntity {
    public:
        virtual ~IEntity() = default;

        // virtual void move() = 0;
        // virtual void rotateLeft() = 0;
        // virtual void rotateRight() = 0;

        virtual std::pair<int, int> getPosition() const = 0;
        virtual void setPosition(int x, int y) = 0;
        
        virtual std::string getId() const = 0;
        virtual void setDirection(Direction direction) = 0;
        virtual void setDirectionFromInt(int direction) = 0;
        virtual sf::Sprite& getSprite() = 0;
        virtual void setupSprite() = 0;
        virtual void setSpritePosition(float tilePosX, float tilePosY, TileType type) = 0;
        virtual int getSpriteSize() const = 0;
        virtual Animation& getAnimation() = 0;
        virtual bool isPlayer() = 0;
        virtual bool isEgg() = 0;
        virtual EntityState getState() const = 0;
        virtual void setState(EntityState state) = 0;
    protected:
    private:
};
