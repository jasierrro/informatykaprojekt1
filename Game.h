#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <cmath>
#include <vector>

const float SZEROKOSC = 800.f;
const float WYSOKOSC = 600.f;
const int ILOSC_KOLUMN = 6;
const int ILOSC_WIERSZY = 7;
const float ROZMIAR_BLOKU_Y = 25.f;
const float ROZMIAR_BLOKU_X = (800.f - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

class Paletka
{
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc)
        : x(x), y(y), szerokosc(szerokosc), wysokosc(wysokosc), predkosc(predkosc)
    {
        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Cyan);
    }

    void moveLeft()
    {
        x -= predkosc;
        shape.setPosition({x, y});
    }

    void moveRight()
    {
        x += predkosc;
        shape.setPosition({x, y});
    }

    void clampToBounds(float width)
    {
        if (x - szerokosc / 2.f < 0.f)
        {
            x = szerokosc / 2.f;
        }
        if (x + szerokosc / 2.f > width)
        {
            x = width - szerokosc / 2.f;
        }
        shape.setPosition({x, y});
    }

    void setPosition(sf::Vector2f pos)
    {
        x = pos.x;
        y = pos.y;
        shape.setPosition({x, y});
    }

    void draw(sf::RenderTarget& target)
    {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};

class Pilka
{
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float x, float y, float vx, float vy, float radius)
        : x(x), y(y), vx(vx), vy(vy), radius(radius)
    {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move()
    {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() { vx = -vx; }
    void bounceY() { vy = -vy; }

    void collideWalls(float width, float height)
    {
        if (x - radius <= 0.f)
        {
            x = radius;
            bounceX();
        }
        if (x + radius >= width)
        {
            x = width - radius;
            bounceX();
        }
        if (y - radius <= 0.f)
        {
            y = radius;
            bounceY();
        }

        shape.setPosition({x, y});
    }

    bool collidePaddle(const Paletka& p)
    {
        float pLeft = p.getX() - p.getSzerokosc() / 2.f;
        float pRight = p.getX() + p.getSzerokosc() / 2.f;
        float pTop = p.getY() - p.getWysokosc() / 2.f;
        float pBottom = p.getY() + p.getWysokosc() / 2.f;

        if (vy > 0.f &&
            x + radius >= pLeft && x - radius <= pRight &&
            y + radius >= pTop && y - radius <= pBottom)
        {
            vy = -std::abs(vy);
            y = pTop - radius;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    void reset(sf::Vector2f pos, sf::Vector2f vel)
    {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }

    void draw(sf::RenderTarget& target)
    {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};

class Stone : public sf::RectangleShape
{
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
        : m_punktyZycia(L), m_jestZniszczony(false)
    {
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        this->setOutlineColor(sf::Color::Black);
        aktualizujKolor();
    }

    void trafienie()
    {
        if (m_jestZniszczony)
        {
            return;
        }
        m_punktyZycia--;
        aktualizujKolor();
        if (m_punktyZycia <= 0)
        {
            m_jestZniszczony = true;
        }
    }

    void aktualizujKolor()
    {
        if (m_punktyZycia >= 0 && m_punktyZycia < 4)
        {
            this->setFillColor(m_colorLUT[m_punktyZycia]);
        }
    }

    bool isDestroyed() const { return m_jestZniszczony; }
    int getHP() const { return m_punktyZycia; }

    void draw(sf::RenderTarget& target) const
    {
        if (!m_jestZniszczony)
        {
            target.draw(*this);
        }
    }
};

class Game
{
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_isGameOver = false;

public:
    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return m_isGameOver; }
    void setGameOver(bool value) { m_isGameOver = value; }

    Paletka& getPaletka() { return m_paletka; }
    Pilka& getPilka() { return m_pilka; }
    std::vector<Stone>& getBloki() { return m_bloki; }
};