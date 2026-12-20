#include "GameState.h"
#include <fstream>

void GameState::capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones)
{
    paddlePosition = {paddle.getX(), paddle.getY()};
    ballPosition = {ball.getX(), ball.getY()};
    ballVelocity = {ball.getVx(), ball.getVy()};

    blocks.clear();
    for (const auto& stone : stones)
    {
        if (!stone.isDestroyed())
        {
            blocks.push_back({stone.getPosition().x, stone.getPosition().y, stone.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks)
    {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    std::string label;

    file >> label >> paddlePosition.x >> paddlePosition.y;
    file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y;

    int blocksCount;
    file >> label >> blocksCount;

    blocks.clear();
    for (int i = 0; i < blocksCount; i++)
    {
        float x, y;
        int hp;
        file >> x >> y >> hp;
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones)
{
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    stones.clear();
    sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
    for (const auto& data : blocks)
    {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}