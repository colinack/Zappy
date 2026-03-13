/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** GameData
*/

#include "GameData.hpp"

GameData::GameData()
    : _mapWidth(0), _mapHeight(0), _timeUnit(0), _winner({false, ""}), _lastServerMessage("") {
}

GameData::~GameData() {
}

GameInfo& GameData::getMapInfo(){
    return _gameInfo;
}

void GameData::initMap(std::pair<int, int> mapSize) {

    int width = mapSize.first;
    int height = mapSize.second;

    _tiles.resize(height);
    for (int y = 0; y < height; y++) {
        _tiles[y].resize(width);
        for (int x = 0; x < width; x++) {
            _tiles[y][x] = Tile();
        }
    }
}


void GameData::setMapSize(int width, int height) {

    _mapHeight = height;
    _mapWidth = width;

    _map.setMapSize(_mapWidth, _mapHeight);

    initMap({width, height});

    std::cout << "Set the map size to width = " << _mapWidth << " and to height = " << _mapHeight << std::endl;
}

int GameData::getMapPixelHeight() {

    return (_mapWidth + _mapHeight) * (_map.getTileSize() / 4.f);
}

int GameData::getMapPixelWidth() {

    return (_mapWidth + _mapHeight) * (_map.getTileSize() / 2.f);
}

int GameData::getMapHeight() {
    return _mapHeight;
}

int GameData::getMapWidth() {
    return _mapWidth;
}

Map& GameData::getMap(){
    return _map;
}

void GameData::setTimeUnit(int timeUnit) {

    _timeUnit = timeUnit;

    std::cout << "Set time Unit to " << _timeUnit << std::endl;
}

std::pair<int, int> GameData::getMapSize() {

    return {_mapWidth, _mapHeight};
}

int GameData::getTimeUnit() {

    return _timeUnit;
}

void GameData::createNewPlayer(std::string id, int x, int y, int orientation, int level, std::string teamName) {
    auto player = std::make_shared<Player>(id, x, y, orientation, teamName);

    player->setLevel(level);
    player->setupSprite();

    _entities.push_back(player);
    _map.getTiles(x, y).addEntities(player);

    std::cout << "Create a new player; id  = " << id << ", x = " << x << ", y = " << y <<
    ", orientation = " << orientation << ", level = " << level << ", team name = " << teamName << std::endl;
}

void GameData::updatePlayerInventory(std::string id, int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6) {

    for (auto &entity : _entities) {
        auto player = std::dynamic_pointer_cast<Player>(entity);
        if (player && player->getId() == id) {
            player->updateInventory(x, y, q0, q1, q2, q3, q4, q5, q6);
            return;
        }
    }

    std::cerr << "Warning: Player with ID " << id << " not found." << std::endl;
}

void GameData::updatePlayerLevel(std::string id, int level) {

    for (auto &entity : _entities) {
        auto player = std::dynamic_pointer_cast<Player>(entity);
        if (player && player->getId() == id) {
            player->setLevel(level);
            return;
        }
    }

    std::cerr << "Warning: Player with ID " << id << " not found." << std::endl;
}

void GameData::playerDeath(std::string id) {
    auto player = getPlayerById(id);
    if (player) {
        player->setState(EntityState::DEAD);
        player->setupSprite();
        return;
    }

    std::cerr << "Warning: Player with ID " << id << " not found." << std::endl; 
}

void GameData::updatePlayerPosition(std::string id, int x, int y, int orientation) {

    auto player = getPlayerById(id);
    if (!player) {
        std::cerr << "Warning: Player with ID " << id << " not found." << std::endl; 
        return;
    }
    
    player->setDirectionFromInt(orientation);
    movePlayer(id, x, y);

}

void GameData::playerBroadcast(std::string id, std::string message) {

    auto player = getPlayerById(id);
    if (player) {
        player->setBroadcastMessage(message);
        return;
    }

    std::cerr << "Warning: Player with ID " << id << " not found." << std::endl; 
}




void GameData::playerDropResource(std::string id, int resourceNumber) {

    resourceNumber = resourceNumber;

    auto player = getPlayerById(id);
    if (player) {
        player->setState(EntityState::DROPPING);
        return;
    }

    std::cerr << "Warning: Player with ID " << id << " not found." << std::endl; 
}

void GameData::playerCollectResource(std::string id, int resourceNumber) {

    resourceNumber = resourceNumber;

    auto player = getPlayerById(id);
    if (player) {
        player->setState(EntityState::COLLECTING);
        player->setupSprite();
        return;
    }

    std::cerr << "Warning: Player with ID " << id << " not found." << std::endl; 
}




void GameData::startIncantation(int x, int y, int level, std::vector<std::string> playerIds) {

    x = x;
    y = y;
    level = level;

    for (const auto &id : playerIds) {
        auto player = getPlayerById(id);
        if (player) {
            player->setState(EntityState::INCANTING);
            player->setupSprite();
        } else {
            std::cerr << "Warning: Player with ID " << id << " not found." << std::endl;
        }
    }
}

void GameData::endIncantation(int x, int y, int result) {

    (void)result;

    if (x < 0 || x >= _mapWidth || y < 0 || y >= _mapHeight) {
        std::cerr << "Warning: endIncantation with invalid tile coordinates (" << x << ", " << y << ")" << std::endl;
        return;
    }

    auto &tile = getMap().getTiles(x, y);
    auto entities = tile.getEntities();

    for (auto &entity : entities) {
        auto player = std::dynamic_pointer_cast<Player>(entity);
        if (player) {
            if (player->getState() != EntityState::DEAD) {
                player->setState(EntityState::ALIVE);
                player->setupSprite();
            }
        }
    }

    return;
}







std::shared_ptr<Player> GameData::getPlayerById(const std::string &id) {

    for (const auto &entity : _entities) {
        auto player = std::dynamic_pointer_cast<Player>(entity);
        if (player && player->getId() == id)
            return player;
    }
    return nullptr;
}

std::shared_ptr<Egg> GameData::getEggById(const std::string &id) {

    for (const auto &entity : _entities) {
        auto egg = std::dynamic_pointer_cast<Egg>(entity);
        if (egg && egg->getId() == id)
            return egg;
    }
    return nullptr;
}




void GameData::createEgg(std::string id, int x, int y, std::string playerId) {

    auto egg = std::make_shared<Egg>(id, x, y, playerId);
    egg->setupSprite();
    _entities.push_back(egg);
    _map.getTiles(x, y).addEntities(egg);
}

void GameData::eggHatched(std::string eggId) {

    auto egg = getEggById(eggId);
    if (egg) {
        egg->setState(EntityState::DEAD);        // pas encore d'animation pour hatched
        egg->setupSprite();
        return;
    }

    std::pair pos = egg->getPosition();
    getMap().getTiles(pos.first, pos.second).removeEntity(egg);

    std::cerr << "Warning: Egg with ID " << eggId << " not found." << std::endl; 
}

void GameData::eggDeath(std::string eggId) {

    auto egg = getEggById(eggId);
    if (egg) {
        egg->setState(EntityState::DEAD);
        return;
    }

    std::cerr << "Warning: Egg with ID " << eggId << " not found." << std::endl; 
}



void GameData::addTeam(std::string teamName) {

    Team newTeam(teamName);

    _teams.push_back(newTeam);
}

// std::vector<Team> GameData::getTeams() {

//     return _teams;
// }

std::vector<std::string> GameData::getTeamNames() {

    std::vector<std::string> names;
    for (auto &team : _teams)
        names.push_back(team.getName());

    return names;
}


void GameData::setTileContent(int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6) {

    if (x >= _mapWidth || y >= _mapHeight) {
        std::cerr << "Warning: Wrong cord x = " << x << " and y = " << y << " not found." << std::endl; 
        return;
    }

    getMap().getTiles(x, y).removeElement();

    getMap().getTiles(x, y).setNbElements(ElementType::FOOD, q0);
    getMap().getTiles(x, y).setNbElements(ElementType::LINEMATE, q1);
    getMap().getTiles(x, y).setNbElements(ElementType::DERAUMERE, q2);
    getMap().getTiles(x, y).setNbElements(ElementType::SIBUR, q3);
    getMap().getTiles(x, y).setNbElements(ElementType::MENDIANE, q4);
    getMap().getTiles(x, y).setNbElements(ElementType::PHIRAS, q5);
    getMap().getTiles(x, y).setNbElements(ElementType::THYSTAME, q6);

    return;
}

Tile& GameData::getTileAt(int x, int y) {

    if (x >= _mapWidth || y >= _mapHeight) {
        throw std::out_of_range("getTileAt: coordonnées invalides (" + std::to_string(x) + ", " + std::to_string(y) + ")");
    }

    return getMap().getTiles(y, x);
}


std::vector<std::shared_ptr<Player>> GameData::getPlayers() {

    std::vector<std::shared_ptr<Player>> players;

    for (const auto& entity : _entities) {
        if (auto player = std::dynamic_pointer_cast<Player>(entity)) {
            players.push_back(player);
        }
    }
    return players;
}

std::vector<std::shared_ptr<Egg>> GameData::getEggs() {

    std::vector<std::shared_ptr<Egg>> eggs;

    for (const auto& entity : _entities) {
        if (auto egg = std::dynamic_pointer_cast<Egg>(entity)) {
            eggs.push_back(egg);
        }
    }
    return eggs;
}

std::vector<std::shared_ptr<IEntity>> GameData::getEntities()
{

    return _entities;
}

void GameData::movePlayer(const std::string& id, int newX, int newY) {

    auto player = getPlayerById(id);
    if (!player)
        return;

    auto [oldX, oldY] = player->getPosition();

    if (oldX == newX && oldY == newY)
        return;

    getMap().getTiles(oldX, oldY).removeEntity(player);

    player->setPosition(newX, newY);
    getMap().getTiles(newX, newY).addEntities(player);
}

void GameData::playerExpulsed(std::string id) {

    auto player = getPlayerById(id);
    if (player) {
        player->setState(EntityState::EXPULSED);
    } else {
        std::cerr << "Warning: Player with ID " << id << " not found." << std::endl;
    }
}

std::map<ElementType, int> GameData::getTotalElementsOnMap() {
    std::map<ElementType, int> totalElements;

    for (int y = 0; y < _mapHeight; ++y) {
        for (int x = 0; x < _mapWidth; ++x) {
            Tile &tile = getMap().getTiles(x, y);
            for (int i = static_cast<int>(ElementType::FOOD); i <= static_cast<int>(ElementType::THYSTAME); ++i) {
                ElementType type = static_cast<ElementType>(i);
                totalElements[type] += tile.getNbElements(type);
            }
        }
    }

    return totalElements;
}


void GameData::endGame(std::string teamName) {
    _winner.first = true;
    _winner.second = teamName;
};

bool GameData::isThereAWinner() {
    return _winner.first;
}

std::string GameData::getWinnerTeamName() {
    return _winner.second;
}


void GameData::serverMessage(std::string message) {
    _lastServerMessage = message;
}