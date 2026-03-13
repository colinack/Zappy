/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** GameInfo
*/

#ifndef GAMEINFO_HPP_
#define GAMEINFO_HPP_

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "../Utils/Enums.hpp"
#include "../Graphical/Texture/TextureFactory.hpp"

class GameInfo {
    public:
        GameInfo();
        ~GameInfo();
        sf::RectangleShape getTopRect() const;
        sf::RectangleShape getBottomRect() const;
        std::map<ElementType, sf::Sprite> getElemSprites() const;
        std::map<ElementType, sf::Text> getElemText() const;
        void setupRectangles(sf::Vector2f windowSize);
        void setupGameInfoSprites();
        void setupGameInfoTexts();
        void setupSpritesOnScreen(sf::Vector2f windowSize);
        void setupTextsOnScreen(sf::Vector2f windowSize);
        // void setupText(sf::Vector2f windowSize);
    private:
        sf::RectangleShape _topRect;
        sf::RectangleShape _bottomRect;
        std::map<ElementType, sf::Sprite> _elementSprite;
        std::map<ElementType, sf::Text> _elementsText;
        sf::Vector2f _elementScale;
        sf::Vector2f _foodScale;
        sf::Font _font;
};

#endif /* !GAMEINFO_HPP_ */
