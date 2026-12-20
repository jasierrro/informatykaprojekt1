#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Game.h"

struct BlockData
{
    float x, y;
    int hp;
};

class GameState
{
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones);
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones);
};