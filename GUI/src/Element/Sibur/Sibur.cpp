/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Sibur
*/

#include "Sibur.hpp"

Sibur::Sibur()
{
    _texture = &TextureFactory::getInstance().getTexture("sibur");
    _type = ElementType::SIBUR;
}

Sibur::~Sibur()
{
}
