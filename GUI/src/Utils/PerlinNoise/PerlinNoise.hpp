/*
** EPITECH PROJECT, 2025
** B-YEP-400-MAR-4-1-zappy-enzo.luis
** File description:
** PerlinNoise
*/

#ifndef PERLINNOISE_HPP_
#define PERLINNOISE_HPP_

#pragma once
#include <vector>
#include <numeric>
#include <random>
#include <algorithm>
#include <cmath>

class PerlinNoise {
    public:
        PerlinNoise(unsigned int seed);
        float noise(float x, float y) const;

    private:
        std::vector<int> p;
        static float fade(float t);
        static float lerp(float a, float b, float t);
        static float grad(int hash, float x, float y);
};

#endif /* !PERLINNOISE_HPP_ */
