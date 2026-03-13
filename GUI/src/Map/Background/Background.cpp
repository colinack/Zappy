/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Background
*/

#include "Background.hpp"

Background::Background()
{
    _backgroundTexture.loadFromFile("./GUI/Assets/Images/water.png");
    _backgroundTextureSize = _backgroundTexture.getSize();
}

Background::~Background()
{
}

sf::Sprite Background::getBackgroundSprite() const {return _backgroundSprite;}

void Background::setupBackground()
{
    _backgroundSprite.setTexture(_backgroundTexture);
    _backgroundSprite.setOrigin(_backgroundSprite.getGlobalBounds().width / 2, _backgroundSprite.getGlobalBounds().height / 2);
    _backgroundSprite.setScale(10, 10);
}
