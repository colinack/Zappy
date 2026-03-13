/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Linemate
*/

#include "Linemate.hpp"

Linemate::Linemate()
{
    _texture = &TextureFactory::getInstance().getTexture("linemate");
    _type = ElementType::LINEMATE;
}

Linemate::~Linemate()
{
}
