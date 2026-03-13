/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** GameInfo
*/

#include "GameInfo.hpp"

GameInfo::GameInfo()
{
    _topRect.setFillColor(sf::Color(190, 120, 60, 160));
    _bottomRect.setFillColor(sf::Color(120, 90, 40, 200));
    _elementScale = {4, 4};
    _foodScale = {2.5, 2.5};

    _font.loadFromFile("./GUI/Assets/Fonts/MicrosoftWin1.ttf");
}

GameInfo::~GameInfo()
{
}

void GameInfo::setupGameInfoSprites()
{
    _elementSprite[ElementType::FOOD].setTexture(TextureFactory::getInstance().getTexture("banana"));
    _elementSprite[ElementType::LINEMATE].setTexture(TextureFactory::getInstance().getTexture("linemate"));
    _elementSprite[ElementType::DERAUMERE].setTexture(TextureFactory::getInstance().getTexture("deraumere"));
    _elementSprite[ElementType::SIBUR].setTexture(TextureFactory::getInstance().getTexture("sibur"));
    _elementSprite[ElementType::MENDIANE].setTexture(TextureFactory::getInstance().getTexture("mendiane"));
    _elementSprite[ElementType::PHIRAS].setTexture(TextureFactory::getInstance().getTexture("phiras"));
    _elementSprite[ElementType::THYSTAME].setTexture(TextureFactory::getInstance().getTexture("thystame"));
}

void GameInfo::setupGameInfoTexts()
{

    _elementsText[ElementType::FOOD].setFont(_font);
    _elementsText[ElementType::FOOD].setFillColor(sf::Color::Black);
    _elementsText[ElementType::FOOD].setCharacterSize(20);
    _elementsText[ElementType::FOOD].setString("0");

    _elementsText[ElementType::LINEMATE].setFont(_font);
    _elementsText[ElementType::LINEMATE].setFillColor(sf::Color::Black);
    _elementsText[ElementType::LINEMATE].setCharacterSize(20);
    _elementsText[ElementType::LINEMATE].setString("0");

    _elementsText[ElementType::DERAUMERE].setFont(_font);
    _elementsText[ElementType::DERAUMERE].setFillColor(sf::Color::Black);
    _elementsText[ElementType::DERAUMERE].setCharacterSize(20);
    _elementsText[ElementType::DERAUMERE].setString("0");

    _elementsText[ElementType::SIBUR].setFont(_font);
    _elementsText[ElementType::SIBUR].setFillColor(sf::Color::Black);
    _elementsText[ElementType::SIBUR].setCharacterSize(20);
    _elementsText[ElementType::SIBUR].setString("0");

    _elementsText[ElementType::MENDIANE].setFont(_font);
    _elementsText[ElementType::MENDIANE].setFillColor(sf::Color::Black);
    _elementsText[ElementType::MENDIANE].setCharacterSize(20);
    _elementsText[ElementType::MENDIANE].setString("0");

    _elementsText[ElementType::PHIRAS].setFont(_font);
    _elementsText[ElementType::PHIRAS].setFillColor(sf::Color::Black);
    _elementsText[ElementType::PHIRAS].setCharacterSize(20);
    _elementsText[ElementType::PHIRAS].setString("0");

    _elementsText[ElementType::THYSTAME].setFont(_font);
    _elementsText[ElementType::THYSTAME].setFillColor(sf::Color::Black);
    _elementsText[ElementType::THYSTAME].setCharacterSize(20);
    _elementsText[ElementType::THYSTAME].setString("0");
}

void GameInfo::setupRectangles(sf::Vector2f windowSize)
{
    float infoZoneX = (windowSize.x * 2.f) / 3.f;
    float infoZoneWidth = windowSize.x - infoZoneX;

    _topRect.setPosition(infoZoneX, 0);
    _topRect.setSize(sf::Vector2f(infoZoneWidth, windowSize.y * 0.7f));

    _bottomRect.setPosition(infoZoneX, windowSize.y * 0.7f);
    _bottomRect.setSize(sf::Vector2f(infoZoneWidth, windowSize.y * 0.3f));
}

void GameInfo::setupSpritesOnScreen(sf::Vector2f windowSize)
{
    sf::Vector2f pos;

    float infoZoneX = (windowSize.x * 2.f) / 3.f;
    float infoZoneWidth = windowSize.x - infoZoneX;

    float bottomRectY = windowSize.y / 3.f;

    pos.x = infoZoneX + (infoZoneWidth/10) - 50;
    pos.y = bottomRectY / 2 + 80;

    int index = 0;
    int spacing = 50;
    for (auto& [type, sprite] : _elementSprite) {
        if (type == ElementType::FOOD){
            sprite.setScale(_foodScale);
            sf::Vector2f position = pos + sf::Vector2f( 10.f, index * spacing);
            sprite.setPosition(position);
        } else {
            sprite.setScale(_elementScale);
            sf::Vector2f position = pos + sf::Vector2f( 0.f, index * spacing);
            sprite.setPosition(position);
        }
        ++index;
    }
}

void GameInfo::setupTextsOnScreen(sf::Vector2f windowSize)
{
    sf::Vector2f pos;

    float infoZoneX = (windowSize.x * 2.f) / 3.f;
    float infoZoneWidth = windowSize.x - infoZoneX;

    float bottomRectY = windowSize.y / 3.f;

    pos.x = infoZoneX + (infoZoneWidth/10) + 20;
    pos.y = bottomRectY / 2 + 100;

    int index = 0;
    int spacing = 50;
    for (auto& [type, text] : _elementsText) {
        sf::Vector2f position = pos + sf::Vector2f( 0.f, index * spacing);
        text.setPosition(position);
        ++index;
    }
}

std::map<ElementType, sf::Sprite> GameInfo::getElemSprites() const
{
    return _elementSprite;
}

std::map<ElementType, sf::Text> GameInfo::getElemText() const {
    return _elementsText;
}

sf::RectangleShape GameInfo::getTopRect() const {return _topRect;}

sf::RectangleShape GameInfo::getBottomRect() const {return _bottomRect;}
