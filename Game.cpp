#include "Game.h"
#include <algorithm>
#include <iostream>

const std::array<sf::Color, 4> Stone::m_colorLUT =
{
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

Game::Game()
    : m_paletka(SZEROKOSC / 2.f, WYSOKOSC - 40.f, 120.f, 20.f, 8.f),
      m_pilka(SZEROKOSC / 2.f, WYSOKOSC / 2.f, 4.f, 4.f, 10.f)
{
    reset();
}

void Game::reset()
{
    m_paletka = Paletka(SZEROKOSC / 2.f, WYSOKOSC - 40.f, 120.f, 20.f, 8.f);
    m_pilka = Pilka(SZEROKOSC / 2.f, WYSOKOSC / 2.f, 4.f, 4.f, 10.f);
    m_isGameOver = false;

    m_bloki.clear();
    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::update(sf::Time dt)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(SZEROKOSC);

    m_pilka.move();
    m_pilka.collideWalls(SZEROKOSC, WYSOKOSC);
    m_pilka.collidePaddle(m_paletka);

    for (auto& blok : m_bloki)
    {
        if (blok.isDestroyed())
        {
            continue;
        }

        float bLeft = blok.getPosition().x;
        float bRight = bLeft + blok.getSize().x;
        float bTop = blok.getPosition().y;
        float bBottom = bTop + blok.getSize().y;

        float px = m_pilka.getX();
        float py = m_pilka.getY();
        float pr = m_pilka.getRadius();

        if (px + pr >= bLeft && px - pr <= bRight &&
            py + pr >= bTop && py - pr <= bBottom)
        {
            float overlapLeft = (px + pr) - bLeft;
            float overlapRight = bRight - (px - pr);
            float overlapTop = (py + pr) - bTop;
            float overlapBottom = bBottom - (py - pr);

            if (std::min(overlapLeft, overlapRight) < std::min(overlapTop, overlapBottom))
            {
                m_pilka.bounceX();
            }
            else
            {
                m_pilka.bounceY();
            }

            blok.trafienie();
            break;
        }
    }

    for (int i = 0; i < m_bloki.size(); i++)
    {
        if (m_bloki[i].isDestroyed())
        {
            m_bloki.erase(m_bloki.begin() + i);
            i--;
        }
    }

    if (m_pilka.getY() - m_pilka.getRadius() > m_paletka.getY() + m_paletka.getWysokosc() / 2.f)
    {
        std::cout << "MISS! KONIEC GRY\n";
        m_isGameOver = true;
    }
}

void Game::render(sf::RenderTarget& target)
{
    for (const auto& blok : m_bloki)
    {
        blok.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}