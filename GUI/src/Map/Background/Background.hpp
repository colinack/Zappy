/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Background
*/

#ifndef BACKGROUND_HPP_
#define BACKGROUND_HPP_

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

class Background {
    public:
        Background();
        ~Background();
        sf::Sprite getBackgroundSprite() const;
        void setupBackground();

    private:
        sf::Texture _backgroundTexture;
        sf::Sprite _backgroundSprite;
        sf::Vector2u _backgroundTextureSize;
};

#endif /* !BACKGROUND_HPP_ */
