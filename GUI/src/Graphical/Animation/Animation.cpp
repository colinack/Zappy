/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Animation
*/

#include "Animation.hpp"

Animation::Animation()
    : _targetSprite(nullptr), _frameTime(0.1f), _elapsedTime(0.0f), _currentFrame(0), _isPlaying(false), _loop(true) {}

Animation::Animation(sf::Sprite& target, float frameTime, bool loop)
    : _targetSprite(&target), _frameTime(frameTime), _elapsedTime(0.0f), _currentFrame(0), _isPlaying(false), _loop(loop) {}

void Animation::setSprite(sf::Sprite& target){_targetSprite = &target;}

void Animation::setFrameTime(float frameTime) {_frameTime = frameTime;}

void Animation::setFrames(const std::vector<sf::IntRect>& frames)
{
    _frames = frames;
    _currentFrame = 0;
    _elapsedTime = 0.0f;

    if (_targetSprite && !_frames.empty())
        _targetSprite->setTextureRect(_frames[0]);
    _targetSprite->setOrigin(_targetSprite->getLocalBounds().width/2, _targetSprite->getLocalBounds().height);
}

void Animation::update(float deltaTime)
{
    if (!_isPlaying || !_targetSprite || _frames.empty())
        return;

    _elapsedTime += deltaTime;

    if (_elapsedTime >= _frameTime) {
        _elapsedTime -= _frameTime;
        _currentFrame++;

        if (_currentFrame >= _frames.size()) {
            if (_loop)
                _currentFrame = 0;
            else {
                _currentFrame = _frames.size() - 1;
                _isPlaying = false;
            }
        }

        _targetSprite->setTextureRect(_frames[_currentFrame]);
    }
}

void Animation::play()
{
    _isPlaying = true;
}

void Animation::stop()
{
    _isPlaying = false;
}

void Animation::reset()
{
    _elapsedTime = 0.0f;
    _currentFrame = 0;
    if (_targetSprite && !_frames.empty())
        _targetSprite->setTextureRect(_frames[0]);
}

void Animation::setLoop(bool loop) {_loop = loop;}

bool Animation::isPlaying() const {return _isPlaying;}
