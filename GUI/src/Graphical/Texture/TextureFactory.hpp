/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** Texture
*/

#ifndef TEXTURE_HPP_
#define TEXTURE_HPP_

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <string>
#include <memory>
#include <stdexcept>
#include <iostream>

class TextureFactory {
    public:
        static TextureFactory& getInstance();

        const sf::Texture& getTexture(const std::string& id, const std::string& path);

        const sf::Texture& getTexture(const std::string& id);

        const sf::SoundBuffer& getSoundBuffer(const std::string& id);

        void loadAll();

    private:
        TextureFactory() = default;
        ~TextureFactory() = default;
        TextureFactory(const TextureFactory&) = delete;
        TextureFactory& operator=(const TextureFactory&) = delete;

        std::unordered_map<std::string, sf::Texture> _textures;
        std::unordered_map<std::string, sf::SoundBuffer> _soundBuffer;
        
};

#endif /* !TEXTURE_HPP_ */
