/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Player
*/

#pragma once
#include "../AEntity.hpp"

class Player : public AEntity{
    public:
        Player();

        Player(std::string id, int x, int y, int orientation, std::string teamName);
        ~Player() = default;
        void setupIdleAnimation();
        void setupIncantingAnimation();
        void setupCollectingAnimation();
        void setupSprite() override;
        void setSpritePosition(float tilePosX, float tilePosY, TileType type) override;
        bool isPlayer() override;
        bool isEgg() override;

        int getLevel() const;
        // int getOrientation() const;
        std::string getTeamName() const;
        std::string getBroadcastMessage() const;

        short getFood() const;
        short getLinemate() const;
        short getDeraumere() const;
        short getSibur() const;
        short getMendiane() const;
        short getPhiras() const;
        short getThystame() const;
        EntityState getPlayerState() const;

        void setLevel(int level);
        // void setOrientation(int orientation);
        void setTeamName(const std::string &teamName);
        void setBroadcastMessage(const std::string &broadcastMessage);

        void setFood(short food);
        void setLinemate(short linemate);
        void setDeraumere(short deraumere);
        void setSibur(short sibur);
        void setMendiane(short mendiane);
        void setPhiras(short phiras);
        void setThystame(short thystame);

        void updateInventory(int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6);

    private:
        sf::Sprite _playerSprite;

        int _level;
        // int _orientation;
        std::string _teamName;
        std::string _broadcastMessage;

        short _food;
        short _linemate;
        short _deraumere;
        short _sibur;
        short _mendiane;
        short _phiras;
        short _thystame;
  
        std::map<std::string, const sf::Texture*> _playerTextures;
        const sf::Texture* _ripTexture;
        std::vector<sf::IntRect> _idleFrames;
        std::vector<sf::IntRect> _collectingFrames;
        std::vector<sf::IntRect> _incantingFrames;
        sf::Sound _deathBell;
        sf::Sound _voice;
};
