/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** IGraphical
*/

#ifndef IGRAPHICAL_HPP_
#define IGRAPHICAL_HPP_

#include <memory>
#include <atomic>
#include <string>

#include "../Utils/Enums.hpp"
#include "../Utils/Queue/CommandQueue.hpp"
#include "../NetworkManager/NetworkParser/NetworkParser.hpp"
#include "../Game/Game.hpp"
#include "../Menu/Menu.hpp"
#include "../Game/GameData/GameData.hpp"
#include "../Graphical/CommandLog/CommandLog.hpp"

class IGraphical {
    public:
        IGraphical() = default;
        virtual ~IGraphical() = default;

        virtual void startGraphical() = 0;
        virtual void setup(int width, int height, std::shared_ptr<CommandQueue<std::string>> commandQueue, std::atomic<bool>& running) = 0;
        virtual void run() = 0;

        virtual void drawMap() = 0;
        virtual void drawGameInfo() = 0;
        virtual void drawSelectedTileInfo(int x, int y) = 0;
        virtual void drawCommandLog() = 0;
        virtual void drawTotalElements() = 0;
        virtual void drawPlayerLine(const std::string& label, const std::string& value, const sf::Font& font, sf::Vector2f basePos, int line) = 0;
        virtual void drawPlayerInventory(const Player& player, sf::Vector2f basePos, const sf::Font& font) = 0;
        virtual void drawPlayerInfo() = 0;

        virtual void handlePlayerNavigation() = 0;
        virtual void handleMenu(Menu &menu) = 0;

        virtual std::string getHostname() const = 0;
        virtual int getPort() const = 0;

        virtual GameState getState() const = 0;
        virtual void setState(GameState state) = 0;

        virtual void handleCameraMovement() = 0;
        virtual void clickOnTile() = 0;
        virtual void zoom() = 0;

        virtual void updateEntity(std::shared_ptr<IEntity> &ent) = 0;
        virtual void displayWinScreen(const std::string& winningTeam) = 0;
    
    protected:
    private:
};

#endif /* !IGRAPHICAL_HPP_ */
