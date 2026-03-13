/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Player
*/

#include "Player.hpp"

Player::Player()
{
}

Player::Player(std::string id, int x, int y, int orientation, std::string teamName)
    : AEntity(id, x, y, orientation), _teamName(teamName) {
        _level = 1;
        _food = 0;
        _linemate = 0;
        _deraumere = 0;
        _sibur = 0;
        _mendiane = 0;
        _phiras = 0;
        _thystame = 0;
        _direction = Direction::RIGHT;          // à mettre random
        _ripTexture = &TextureFactory::getInstance().getTexture("rip");
        _playerTextures["idle_left"] = &TextureFactory::getInstance().getTexture("idle_left");
        _playerTextures["idle_right"] = &TextureFactory::getInstance().getTexture("idle_right");
        _playerTextures["collecting_left"] = &TextureFactory::getInstance().getTexture("collecting_left");
        _playerTextures["collecting_right"] = &TextureFactory::getInstance().getTexture("collecting_right");
        _playerTextures["incanting_left"] = &TextureFactory::getInstance().getTexture("incanting_left");
        _playerTextures["incanting_right"] = &TextureFactory::getInstance().getTexture("incanting_right");

        _deathBell.setBuffer(TextureFactory::getInstance().getSoundBuffer("death"));
        _voice.setBuffer(TextureFactory::getInstance().getSoundBuffer("voice"));
        _voice.setLoop(true);

        _idleFrames = {
            {0, 0, 350, 350}, {350, 0, 350, 350}
        };
        _collectingFrames = {
            {0, 0, 350, 350}, {350, 0, 350, 350}
        };
        _incantingFrames = {
            {0, 0, 350, 350}, {350, 0, 350, 350}, {700, 0, 350, 350}, {1050, 0, 350, 350}, {1400, 0, 350, 350}
        };
        _scale = 0.25;
        _spriteSize = 350 * _scale;

        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> dist(1, 3);
        int random = dist(rng);
        if (random == 1)
            _direction = Direction::LEFT;
        else
            _direction = Direction::RIGHT;
}

int Player::getLevel() const {
    return _level;
}

// int Player::getOrientation() const {
//     return _orientation;
// }

std::string Player::getTeamName() const {
    return _teamName;
}

std::string Player::getBroadcastMessage() const {
    return _broadcastMessage;
}



short Player::getFood() const {
    return _food;
}

short Player::getLinemate() const {
    return _linemate;
}

short Player::getDeraumere() const {
    return _deraumere;
}

short Player::getSibur() const {
    return _sibur;
}

short Player::getMendiane() const {
    return _mendiane;
}

short Player::getPhiras() const {
    return _phiras;
}

short Player::getThystame() const {
    return _thystame;
}

void Player::setLevel(int level) {
    _level = level;
}

// void Player::setOrientation(int orientation) {
//     _orientation = orientation;
// }

void Player::setTeamName(const std::string &teamName) {
    _teamName = teamName;
}

void Player::setBroadcastMessage(const std::string &message) {
    _broadcastMessage = message;
}


void Player::setFood(short food) {
    _food = food;
}

void Player::setLinemate(short linemate) {
    _linemate = linemate;
}

void Player::setDeraumere(short deraumere) {
    _deraumere = deraumere;
}

void Player::setSibur(short sibur) {
    _sibur = sibur;
}

void Player::setMendiane(short mendiane) {
    _mendiane = mendiane;
}

void Player::setPhiras(short phiras) {
    _phiras = phiras;
}

void Player::setThystame(short thystame) {
    _thystame = thystame;
}

bool Player::isPlayer(){
    return true;
}

bool Player::isEgg(){
    return false;
}

void Player::updateInventory(int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6) {
    (void)x;
    (void)y;
    _food = q0;
    _linemate = q1;
    _deraumere = q2;
    _sibur = q3;
    _mendiane = q4;
    _phiras = q5;
    _thystame = q6;
}

void Player::setupSprite()
{
    if (_state == EntityState::ALIVE){
        _voice.stop();
        setupIdleAnimation();
    } else if (_state == EntityState::INCANTING){
        _voice.play();
        setupIncantingAnimation();
    } else if (_state == EntityState::COLLECTING)
        setupCollectingAnimation();
    else if (_state == EntityState::DEAD){
        _deathBell.play();
        _sprite.setTexture(*_ripTexture);
        _sprite.setOrigin(_sprite.getLocalBounds().width/2, _sprite.getLocalBounds().height/2);
        _animation.stop();
        _sprite.setScale(0.3, 0.3);
    }
}

void Player::setupCollectingAnimation()
{
    if (_direction == Direction::LEFT)
        _sprite.setTexture(*_playerTextures["collecting_left"]);
    else
        _sprite.setTexture(*_playerTextures["collecting_right"]);
    _animation.setSprite(_sprite);
    _animation.setFrames(_collectingFrames);
    _animation.setFrameTime(0.4);
    _animation.setLoop(false);
    _animation.play();
    _sprite.setScale({_scale, _scale});
}

void Player::setupIncantingAnimation()
{
    if (_direction == Direction::LEFT)
        _sprite.setTexture(*_playerTextures["incanting_left"]);
    else
        _sprite.setTexture(*_playerTextures["incanting_right"]);
    _animation.setSprite(_sprite);
    _animation.setFrames(_incantingFrames);
    _animation.setFrameTime(0.2f);
    _animation.setLoop(true);
    _animation.play();
    _sprite.setScale({_scale, _scale});
}

void Player::setupIdleAnimation()
{
    if (_direction == Direction::LEFT){
        _sprite.setTexture(*_playerTextures["idle_left"]);
    } else if (_direction == Direction::RIGHT) {
        _sprite.setTexture(*_playerTextures["idle_right"]);
    }
    _animation.setSprite(_sprite);
    _animation.setFrames(_idleFrames);
    _animation.setFrameTime(0.2f);
    _animation.setLoop(true);
    _animation.play();
    _sprite.setScale({_scale, _scale});
}

void Player::setSpritePosition(float tilePosX, float tilePosY, TileType type)
{
    float offsetY = 10.f;
    float offsetX = 0.f;

    if (type == TileType::GRASS_HALF || type == TileType::GRASS_HALF_ROCKS)
        offsetY = 40.f;
    if (_state == EntityState::DEAD)
        offsetX = 15;
    _sprite.setPosition(tilePosX + offsetX, tilePosY + offsetY);
}