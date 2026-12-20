#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <vector>
#include "Game.h"
#include "GameState.h"

#define MAX_LICZBA_POZIOMOW 4

class Menu
{
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    Menu(float width, float height);
    ~Menu() {};
    void przesunG();
    void przesunD();
    int getSelectedItem() { return selectedItem; }
    void draw(sf::RenderWindow& window);
};

Menu::Menu(float width, float height)
{
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        return;
    }

    sf::Text t(font);
    t.setFont(font);
    t.setFillColor(sf::Color::Cyan);
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 1));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setString("Wczytaj gre");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 2));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setString("Ostatnie wyniki");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 3));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setString("Wyjscie");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 4));
    menu.push_back(t);
}

void Menu::draw(sf::RenderWindow& window)
{
    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++)
    {
        window.draw(menu[i]);
    }
}

void Menu::przesunG()
{
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
    {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = MAX_LICZBA_POZIOMOW - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void Menu::przesunD()
{
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
    {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= MAX_LICZBA_POZIOMOW)
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void myDelay(int opoznienie)
{
    sf::Clock zegar;
    sf::Time czas;
    while (1)
    {
        czas = zegar.getElapsedTime();
        if (czas.asMilliseconds() > opoznienie)
        {
            zegar.restart();
            break;
        }
    }
}

enum class StanGry
{
    Menu,
    Playing,
    Scores,
    Exiting
};

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    StanGry currentState = StanGry::Menu;
    sf::Clock deltaClock;

    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == StanGry::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        myDelay(250);
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        myDelay(250);
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            game.reset();
                            currentState = StanGry::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                        {
                            GameState state;
                            if (state.loadFromFile("zapis.txt"))
                            {
                                state.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                                game.setGameOver(false);
                                currentState = StanGry::Playing;
                                std::cout << "Gra wczytana!" << std::endl;
                            }
                            else
                            {
                                std::cout << "Nie udalo sie wczytac pliku zapis.txt!" << std::endl;
                            }
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            std::cout << "Najlepsze wyniki..." << std::endl;
                            currentState = StanGry::Scores;
                        }
                        else if (menu.getSelectedItem() == 3)
                        {
                            currentState = StanGry::Exiting;
                        }
                    }
                }
                else if (currentState == StanGry::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        GameState state;
                        state.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        state.saveToFile("zapis.txt");
                        std::cout << "Gra zapisana!" << std::endl;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = StanGry::Menu;
                    }
                }
                else if (currentState == StanGry::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = StanGry::Menu;
                    }
                }
            }
        }

        switch (currentState)
        {
            case StanGry::Menu:
                break;

            case StanGry::Playing:
                game.update(dt);
                if (game.isGameOver())
                {
                    currentState = StanGry::Menu;
                }
                break;

            case StanGry::Scores:
                break;

            case StanGry::Exiting:
                window.close();
                break;
        }

        window.clear();

        if (currentState == StanGry::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == StanGry::Playing)
        {
            game.render(window);
        }

        window.display();
    }

    return 0;
}