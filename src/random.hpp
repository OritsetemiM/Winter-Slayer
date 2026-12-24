#pragma once
#include <random>

inline std::mt19937& getRandomGenerator()
{
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

inline int randomTime(const int min, const int max)
{
    std::uniform_int_distribution<> distr(min, max);
    int randomTime = distr(getRandomGenerator());

    return randomTime;


}