/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Mendiane
*/

#include "Mendiane.hpp"

Mendiane::Mendiane()
{
    _texture = &TextureFactory::getInstance().getTexture("mendiane");
    _type = ElementType::MENDIANE;
}

Mendiane::~Mendiane()
{
}
