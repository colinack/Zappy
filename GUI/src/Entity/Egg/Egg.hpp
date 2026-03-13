/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Egg
*/

#pragma once
#include "../AEntity.hpp"

class Egg : public AEntity{
    public:
        Egg(std::string id, int x, int y, std::string playerId);
        ~Egg() = default;

        const std::string &getPlayerId() const;
        void setupSprite() override;

        bool isPlayer() override;
        bool isEgg() override;

        void setSpritePosition(float tilePosX, float tilePosY, TileType type) override;

    private:
        std::string _playerId;
        const sf::Texture* _eggTexture;
        sf::Sprite _eggSprite;
};
