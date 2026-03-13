/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** GameData
*/

#ifndef GAMEDATA_HPP_
#define GAMEDATA_HPP_

#include <iostream>
#include <mutex>
#include <vector>
#include <string>
#include "../../Map/Tile/Tile.hpp"
#include "../../Entity/Player/Player.hpp"
#include "../../Entity/Egg/Egg.hpp"
#include "../../Entity/Team/Team.hpp"
#include "../../Map/Map.hpp"
#include "../../GameInfo/GameInfo.hpp"

class GameData {
    public:
        GameData();
        ~GameData();

        void setMapSize(int width, int height);
        void setTimeUnit(int timeUnit);

        std::pair<int, int> getMapSize();
        int getTimeUnit();

        void createNewPlayer(std::string id, int x, int y, int orientation, int level, std::string team);
        void updatePlayerInventory(std::string id, int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6);
        void updatePlayerLevel(std::string id, int level);
        void playerDeath(std::string id);
        void updatePlayerPosition(std::string id, int x, int y, int orientation);
        void playerBroadcast(std::string id, std::string message);

        void playerDropResource(std::string id, int resourceNumber);
        void playerCollectResource(std::string id, int resourceNumber);

        void startIncantation(int x, int y, int level, std::vector<std::string> playerIds);
        void endIncantation(int x, int y, int result);

        std::shared_ptr<Egg> getEggById(const std::string &id);

        void createEgg(std::string id, int x, int y, std::string playerId);
        void eggHatched(std::string eggId);
        void eggDeath(std::string eggId);

        void addTeam(std::string teamName);
        // std::vector<Team> getTeams();
        std::vector<std::string> getTeamNames();
    
        void movePlayer(const std::string &id, int newX, int newY);
        void playerExpulsed(std::string id);

        void setTileContent(int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6);
        Tile& getTileAt(int x, int y);

        std::vector<std::shared_ptr<Player>> getPlayers();
        std::vector<std::shared_ptr<Egg>> getEggs();
        std::vector<std::shared_ptr<IEntity>> getEntities();

        int getMapPixelHeight();
        int getMapPixelWidth();

        int getMapHeight();
        int getMapWidth();
        Map& getMap();
        GameInfo& getMapInfo();

        std::map<ElementType, int> getTotalElementsOnMap();

        void endGame(std::string teamName);
        bool isThereAWinner();
        std::string getWinnerTeamName();

        void serverMessage(std::string message);

    private:
        // std::mutex _mutex;

        int _mapWidth;
        int _mapHeight;
        int _timeUnit;

        void initMap(std::pair<int, int> mapSize);
        std::shared_ptr<Player> getPlayerById(const std::string &id);

        std::pair<bool, std::string> _winner;

        std::string _lastServerMessage;

        std::vector<std::shared_ptr<IEntity>> _entities;
        std::vector<std::vector<Tile>> _tiles;
        std::vector<Team> _teams;

        // GAME
        Map _map;
        GameInfo _gameInfo;
};

#endif /* !GAMEDATA_HPP_ */
