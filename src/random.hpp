#pragma once
#include <random>

inline std::mt19937& getRandomGenerator()
{
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

inline float randomTime(const float min, const float max)
{
    std::uniform_real_distribution<> distr(min, max);
    float randomTime = distr(getRandomGenerator());

    return randomTime;


}