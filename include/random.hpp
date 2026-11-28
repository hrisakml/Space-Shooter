#pragma once
#include <random>

inline float getRandom(int x, int y){
    std::mt19937 gen{std::random_device{}()};
    std::uniform_real_distribution<float> dist(x, y);

    return dist(gen);
}

inline float getRandomInt(int x, int y){
    std::mt19937 gen{std::random_device{}()};
    std::uniform_int_distribution<> dist(x, y);

    return dist(gen);
}