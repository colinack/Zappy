/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Thystame
*/

#include "Thystame.hpp"

Thystame::Thystame()
{
    _texture = &TextureFactory::getInstance().getTexture("thystame");
    _type = ElementType::THYSTAME;
}

Thystame::~Thystame()
{
}
