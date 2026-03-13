/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Graphical
*/

#include "Graphical.hpp"

Graphical::Graphical() 
    : _running(nullptr) {
    TextureFactory::getInstance().loadAll();
}

Graphical::~Graphical() {}

void Graphical::setup(int width, int height, std::shared_ptr<CommandQueue<std::string>> commandQueue, std::atomic<bool>& running)
{
    _running = &running;
    _dispMiniMap = false;
    _dispTileInfo = false;

    _width = width;
    _height = height;

    _selectedTilePos = {0, 0};

    _commandQueue = commandQueue;

    _gameData = std::make_shared<GameData>();
    _parser = std::make_unique<NetworkParser>(*_gameData);

    while (_gameData->getMapHeight() == 0) {
        std::optional<std::string> optStr = _commandQueue->pop();

        if (optStr.has_value()) {
            std::string msg = optStr.value();

            std::istringstream iss(msg);
            std::string line;
            while (std::getline(iss, line)) {
                if (!line.empty()) {
                    _parser->parse(line);
                }
            }
        }
    }

    startGraphical();
}

void Graphical::setState(GameState state) {_state = state;}

GameState Graphical::getState() const {return _state;}

std::string Graphical::getHostname() const {return _hostname;}

int Graphical::getPort() const {return _port;}

void Graphical::startGraphical()
{
    _mode.bitsPerPixel = BITS_PER_PIX;
    _mode.height = _height;
    _mode.width = _width;
    _window.create(_mode, "Zappy");
    _icon.loadFromFile(ICON_PATH);
    _window.setIcon(ICON_WIDTH, ICON_HEIGHT, _icon.getPixelsPtr());

    setupMusic();

    _defaultView = _window.getDefaultView();

    sf::FloatRect viewport(0.f, 0.f, 1.f, 1.f);
    _gameView.setViewport(viewport);
    _gameView.setSize(sf::Vector2f(_width, _height));
    _gameView.setCenter(_gameView.getSize() / 2.f);
    
    _cameraSpeed = 500.f;
    _mapCameraCenter = {
        static_cast<float>((_width * 2.f / 3.f) / 2),
        static_cast<float>(_height / 2 + (_gameData->getMapPixelHeight()/2))
    };
    _gameData->getMap().setupMap(_gameData->getMapHeight(), _gameData->getMapWidth(), _mapCameraCenter);
    _gameData->getMapInfo().setupGameInfoSprites();
    _gameData->getMapInfo().setupGameInfoTexts();
}

void Graphical::updateEntity(std::shared_ptr<IEntity> &ent){
    if (ent->getState() != EntityState::DEAD){
        ent->getAnimation().update(_deltaTime);
        if (ent->getState() == EntityState::COLLECTING && !ent->getAnimation().isPlaying()){
                ent->setState(EntityState::ALIVE);
                ent->setupSprite();
            }
        _window.draw(ent->getSprite());
    } else {
        if (ent->isPlayer()){
            _window.draw(ent->getSprite());
        }
    }
}


void Graphical::displayWinScreen(const std::string& winningTeam) {
    sf::Texture winTexture;
    if (!winTexture.loadFromFile("./GUI/Assets/Images/cadre.png")) {
        std::cerr << "Error loading win screen texture." << std::endl;
        return;
    }

    sf::Font font;

    if (!font.loadFromFile("./GUI/Assets/Fonts/MicrosoftWin1.ttf")) {
        std::cerr << "Error loading win font" << std::endl;
        return;
    }

    sf::Sprite winSprite(winTexture);
    sf::FloatRect spriteBounds = winSprite.getLocalBounds();
    sf::Vector2u windowSize = _window.getSize();

    winSprite.setScale(0.70f, 0.70f);
    winSprite.setOrigin(spriteBounds.width / 2.f, spriteBounds.height / 2.f);
    winSprite.setPosition(windowSize.x / 2.f, windowSize.y / 2.f);

    sf::Text teamText;
    teamText.setFont(font);
    teamText.setString(winningTeam);
    teamText.setCharacterSize(36);
    teamText.setFillColor(sf::Color::White);
    sf::FloatRect teamBounds = teamText.getLocalBounds();
    teamText.setOrigin(teamBounds.width / 2.f, teamBounds.height / 2.f);
    teamText.setPosition(windowSize.x / 2.f, windowSize.y / 2.f - 65.f);

    sf::Text winText;
    winText.setFont(font);
    winText.setString("Won !");
    winText.setCharacterSize(28);
    winText.setFillColor(sf::Color::White);
    sf::FloatRect winBounds = winText.getLocalBounds();
    winText.setOrigin(winBounds.width / 2.f, winBounds.height / 2.f);
    winText.setPosition(windowSize.x / 2.f, windowSize.y / 2.f - 10.f);

    _window.draw(winSprite);
    _window.draw(teamText);
    _window.draw(winText);
}



void Graphical::drawMap()
{
    sf::Sprite background = _gameData->getMap().getBackground().getBackgroundSprite();
    background.setPosition(_mapCameraCenter);
    _window.draw(background);

    for (int y = 0; y < _gameData->getMapHeight(); ++y) {
        for (int x = 0; x < _gameData->getMapWidth(); ++x) {
            Tile& tile = _gameData->getMap().getTiles(x, y);
            _window.draw(tile.getSprite());

            auto elements = tile.getElements();
            for (auto& elem: elements)
                _window.draw(elem->getSprite());

            tile.setEntitiesPos();
            auto entities = tile.getEntities();
            for (auto& ent : entities) {
                updateEntity(ent);
            }
        }
    }
}

void Graphical::drawSelectedTileInfo(int x, int y) {

    for (auto& [type, text] : _gameData->getMapInfo().getElemText()) {
        int nbElement = _gameData->getMap().getTiles(x, y).getNbElements(type);
        std::string typeName = toString(type);

        text.setString(typeName + ": " + std::to_string(nbElement));
        _window.draw(text);
    }
}

void Graphical::drawCommandLog() {

    sf::Font font  = _commandLog.getFont();

    auto commands = _commandLog.getCommands();

    float y = 15;

    float infoZoneX = (_window.getSize().x * 2.f) / 3.f + 370;
    float infoZoneWidth = _window.getSize().x - infoZoneX;
    float x = infoZoneX + (infoZoneWidth / 10) - 40;

    for (const auto& cmd : commands) {
        sf::Text text(cmd, font, 18);
        text.setFillColor(sf::Color::Black);
        text.setPosition(x, y);
        _window.draw(text);
        y += 15.f;
    }
}

void Graphical::drawTotalElements() {
    const auto& totalMap = _gameData->getTotalElementsOnMap();
    const sf::Font& font = _commandLog.getFont();


    sf::Vector2f windowSize = static_cast<sf::Vector2f>(_window.getSize());

    float infoZoneX = (windowSize.x * 2.f) / 3.f - 130;
    float infoZoneWidth = windowSize.x - infoZoneX;
    float bottomRectY = 0;

    sf::Vector2f basePos;
    basePos.x = infoZoneX + (infoZoneWidth / 10.f) + 70.f;
    basePos.y = bottomRectY / 2.f + 20.f;

    int index = 0;
    const int spacing = 18;

    for (const auto& [type, count] : totalMap) {
        std::string typeName = toString(type);
        sf::Text text(typeName + " : " + std::to_string(count), font, 18);
        text.setFillColor(sf::Color::Black);
        text.setPosition(basePos + sf::Vector2f(0.f, index * spacing));
        _window.draw(text);
        ++index;
    }
}


void Graphical::drawGameInfo()
{
    sf::Vector2f windowSize = static_cast<sf::Vector2f>(_window.getSize());

    _gameData->getMapInfo().setupRectangles(windowSize);
    _gameData->getMapInfo().setupSpritesOnScreen(windowSize);
    _gameData->getMapInfo().setupTextsOnScreen(windowSize);

    _gameData->getMap().getTiles(_selectedTilePos.first, _selectedTilePos.second).selectTile();  // gère la tile séléctionnée

    _window.setView(_defaultView);
    _window.draw(_gameData->getMapInfo().getTopRect());
    _window.draw(_gameData->getMapInfo().getBottomRect());

    for (auto& [type, sprite] : _gameData->getMapInfo().getElemSprites())
        _window.draw(sprite);

    drawSelectedTileInfo(_selectedTilePos.first, _selectedTilePos.second);

    drawCommandLog();
    drawTotalElements();
}

void Graphical::drawPlayerLine(const std::string& label, const std::string& value, const sf::Font& font, sf::Vector2f basePos, int line)
{
    sf::Text text(label + ": " + value, font, 18);
    text.setFillColor(sf::Color::Black);
    text.setPosition(basePos + sf::Vector2f(0.f, line * 22.f));
    _window.draw(text);
}

void Graphical::drawPlayerInventory(const Player& player, sf::Vector2f basePos, const sf::Font& font) {

    const std::vector<std::pair<std::string, short>> inventory = {
        {"Food", player.getFood()},
        {"Linemate", player.getLinemate()},
        {"Deraumere", player.getDeraumere()},
        {"Sibur", player.getSibur()},
        {"Mendiane", player.getMendiane()},
        {"Phiras", player.getPhiras()},
        {"Thystame", player.getThystame()}
    };

    int line = 0;
    for (const auto& [name, amount] : inventory) {
        sf::Text text(name + ": " + std::to_string(amount), font, 18);
        text.setFillColor(sf::Color::Black);
        text.setPosition(basePos + sf::Vector2f(0.f, line * 22.f));
        _window.draw(text);
        ++line;
    }
}


void Graphical::drawPlayerInfo() {

    const auto& players = _gameData->getPlayers();
    if (players.empty())
        return;

    if (_selectedPlayerIndex >= players.size())
        _selectedPlayerIndex = 0;

    const auto& player = players[_selectedPlayerIndex];
    const sf::Font& font = _commandLog.getFont();
    sf::Vector2f windowSize = static_cast<sf::Vector2f>(_window.getSize());

    float infoZoneX = (windowSize.x * 2.f) / 3.f;
    float infoZoneWidth = windowSize.x - infoZoneX;
    float baseY = windowSize.y * 2.f / 3.f + 100.f;

    sf::Vector2f basePos;
    basePos.x = infoZoneX + (infoZoneWidth / 10.f);
    basePos.y = baseY;

    drawPlayerLine("Player ID", player->getId(), font, basePos, 0);
    drawPlayerLine("State", playerStateToString(player->getState()), font, basePos, 1);
    drawPlayerLine("Level", std::to_string(player->getLevel()), font, basePos, 2);
    drawPlayerLine("Team", player->getTeamName(), font, basePos, 3);

    sf::Vector2f inventoryPos = basePos + sf::Vector2f(250.f, 0.f);
    drawPlayerInventory(*player, inventoryPos, font);
}

void Graphical::handlePlayerNavigation() {

    const auto& players = _gameData->getPlayers();

    if (players.empty()) {
        return;
    }

    static bool leftPressed = false;
    static bool rightPressed = false;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        if (!leftPressed) {
            leftPressed = true;
            if (_selectedPlayerIndex > 0)
                --_selectedPlayerIndex;
            else
                _selectedPlayerIndex = players.size() - 1;
        }
    } else {
        leftPressed = false;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        if (!rightPressed) {
            rightPressed = true;
            _selectedPlayerIndex = (_selectedPlayerIndex + 1) % players.size();
        }
    } else {
        rightPressed = false;
    }
}

void Graphical::zoom()
{
    static float currentZoom = 1.0f;
    const float zoomStep = 0.005f;
    const float minZoom = 0.5f;
    const float maxZoom = 2.0f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Add) || sf::Keyboard::isKeyPressed(sf::Keyboard::Equal)) {
        if (currentZoom > minZoom) {
            _gameView.zoom(1.0f - zoomStep);
            currentZoom *= (1.0f - zoomStep);
        }
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Subtract)) {
        if (currentZoom < maxZoom) {
            _gameView.zoom(1.0f + zoomStep);
            currentZoom *= (1.0f + zoomStep);
        }
    }
    _window.setView(_gameView);
}

void Graphical::clickOnTile()
{
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
        sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos, _gameView);

        int tileSize = _gameData->getMap().getTileSize();
        float halfTileW = tileSize / 2.f;
        float quarterTileH = tileSize / 4.f;

        float mapWidth = static_cast<float>(_gameData->getMapWidth());
        float mapHeight = static_cast<float>(_gameData->getMapHeight());

        float startX = _mapCameraCenter.x;
        float startY = _mapCameraCenter.y - ((mapWidth + mapHeight) * tileSize) / 4.f;

        float relX = worldPos.x - startX;
        float relY = worldPos.y - startY;

        int x = static_cast<int>((relY / quarterTileH + relX / halfTileW) / 2);
        int y = static_cast<int>((relY / quarterTileH - relX / halfTileW) / 2);

        if (x >= 0 && y >= 0 && x < _gameData->getMapWidth() && y < _gameData->getMapHeight()) {
            for (int i = 0; i < _gameData->getMapHeight(); ++i) {
                for (int j = 0; j < _gameData->getMapWidth(); ++j)
                    _gameData->getMap().getTiles(j, i).unselectTile();
            }
            _selectedTilePos.first = x; _selectedTilePos.second = y;
        }
    }
}

void Graphical::handleCameraMovement()
{
    sf::Vector2f movement(0.f, 0.f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z))
        movement.y -= _cameraSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        movement.y += _cameraSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
        movement.x -= _cameraSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        movement.x += _cameraSpeed;
    _gameView.move(movement * _deltaTime);
}

void Graphical::handleMenu(Menu &menu)
{
    menu.handleEvent(_event);
    if (menu.isPlayClicked()) {
        _hostname = menu.getIp();
        _port = atoi(menu.getPort().c_str());
        _state = GameState::GAME;
    }
}

void Graphical::setupMusic(){
    // backgroud music
    _music.openFromFile("./GUI/Assets/Sounds/ACmusic.wav");
    _music.setLoop(true);
    _music.play();
}

void Graphical::run()
{
    Menu menu(_window);
    
    while (_window.isOpen()) {
        std::optional<std::string> optStr = _commandQueue->pop();

        if (optStr.has_value()) {
            std::string msg = optStr.value();

            _parser->parse(msg);
            _commandLog.addCommand(msg);
        }
        _deltaTime = clock.restart().asSeconds();
        while (_window.pollEvent(_event)) {
            if (_event.type == sf::Event::Closed ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape) || (*_running) == false) {
                _window.close();
                if (*_running)
                    (*_running) = false;
            }
            if (_state == GameState::MENU)
                handleMenu(menu);
        }
        _window.clear();
        switch (_state) {
            case GameState::MENU:
                _window.setView(_defaultView);
                menu.draw();
                break;
            case GameState::GAME:
                if (!_gameData->isThereAWinner()) {
                    handleCameraMovement();
                    handlePlayerNavigation();
                }
                zoom();
                _window.setView(_gameView);
                clickOnTile();
                drawMap();
                drawGameInfo();
                drawPlayerInfo();
                if (_gameData->isThereAWinner())
                    displayWinScreen(_gameData->getWinnerTeamName());
                break;
            default:
                break;
        }
        _window.display();
    }
    return;
}
