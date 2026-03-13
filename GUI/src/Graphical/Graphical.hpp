/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Graphical
*/

#pragma once
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <algorithm>
#include <atomic>

#include "IGraphical.hpp"

#include "../Utils/Enums.hpp"
#include "../Utils/Queue/CommandQueue.hpp"
#include "../NetworkManager/NetworkParser/NetworkParser.hpp"
#include "../Game/Game.hpp"
#include "../Menu/Menu.hpp"
#include "../Game/GameData/GameData.hpp"
#include "../Graphical/CommandLog/CommandLog.hpp"

class Graphical : IGraphical {
    public:
        Graphical();
        ~Graphical();

        void startGraphical() override;
        void setup(int width, int height, std::shared_ptr<CommandQueue<std::string>> commandQueue, std::atomic<bool>& running) override;
        void run() override;

        void drawMap() override;
        void drawGameInfo() override;
        void drawSelectedTileInfo(int x, int y) override;
        void drawCommandLog() override;
        void drawTotalElements() override;
        void drawPlayerLine(const std::string& label, const std::string& value, const sf::Font& font, sf::Vector2f basePos, int line) override;
        void drawPlayerInventory(const Player& player, sf::Vector2f basePos, const sf::Font& font) override;
        void drawPlayerInfo() override;

        void handlePlayerNavigation() override;
        void handleMenu(Menu &menu) override;

        std::string getHostname() const override;
        int getPort() const override;

        GameState getState() const override;
        void setState(GameState state) override;

        void handleCameraMovement() override;
        void clickOnTile() override;
        void zoom() override;

        void updateEntity(std::shared_ptr<IEntity> &ent) override;
        void displayWinScreen(const std::string& winningTeam) override;

        void setupMusic();

    private:
        Game _game;
        std::shared_ptr<GameData> _gameData;

        std::unique_ptr<NetworkParser> _parser;

        std::shared_ptr<CommandQueue<std::string>> _commandQueue;
        CommandLog _commandLog;

        size_t _selectedPlayerIndex = 0;

        sf::RenderWindow _window;
        sf::Event _event;
        sf::VideoMode _mode;
        sf::Image _icon;
        sf::View _gameView;
        sf::View _defaultView;

        sf::Clock clock;
        sf::Time elapsed;

        int _port;
        std::string _hostname;

        int _width;
        int _height;
        float _deltaTime;
        float _cameraSpeed;
        bool _dispMiniMap;
        bool _dispTileInfo;
        std::atomic<bool>* _running;
        GameState _state;
        sf::Vector2f _mapCameraCenter;
        std::pair<int, int> _selectedTilePos;

        sf::Music _music;
};
