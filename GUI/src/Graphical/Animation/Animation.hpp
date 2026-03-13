/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Animation
*/

#ifndef ANIMATION_HPP_
#define ANIMATION_HPP_

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

class Animation {
    public:
        Animation();
        Animation(sf::Sprite& target, float frameTime, bool loop = true);

        void setFrames(const std::vector<sf::IntRect>& frames);
        void update(float deltaTime);
        void play();
        void stop();
        void reset();
        void setLoop(bool loop);
        void setSprite(sf::Sprite& target);
        void setFrameTime(float frameTime);

        bool isPlaying() const;

    private:
        sf::Sprite* _targetSprite;
        std::vector<sf::IntRect> _frames;
        float _frameTime;
        float _elapsedTime;
        std::size_t _currentFrame;
        bool _isPlaying;
        bool _loop;
};

#endif /* !ANIMATION_HPP_ */
