/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Phiras
*/

#include "Phiras.hpp"

Phiras::Phiras()
{
    _texture = &TextureFactory::getInstance().getTexture("phiras");
    _type = ElementType::PHIRAS;
}

Phiras::~Phiras()
{
}
