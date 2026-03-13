/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** AEntity
*/

#pragma once

#include "IEntity.hpp"

class AEntity : public IEntity{
    public:
        AEntity();
        AEntity(std::string id, int x, int y, int orientation);
        virtual ~AEntity() = default;
    
        std::pair<int, int> getPosition() const override;
        void setPosition(int x, int y) override;
        void setDirection(Direction direction) override;
        void setDirectionFromInt(int direction) override;
        sf::Sprite& getSprite() override;

        std::string getId() const override;

        int getSpriteSize() const override;

        Animation& getAnimation() override;

        EntityState getState() const override;
        void setState(EntityState state) override;

    protected:
        std::string _id;
        std::pair<int, int> _position;
        sf::Sprite _sprite;
        Direction _direction;
        float _scale;
        int _spriteSize;
        Animation _animation;
        EntityState _state;
};
