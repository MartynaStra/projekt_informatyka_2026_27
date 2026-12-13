#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include <optional>
#include <string>
#include "Menu.hpp"
#include "Gra.hpp"
#include "Wyniki.hpp"
#include "Gracz.hpp"


enum class StanGry { Menu, Rozgrywka, Wyniki, Wyjscie };

int main()
{
    sf::RenderWindow okno(sf::VideoMode({800, 600}), "Space Invaders");
    okno.setFramerateLimit(60);

    Menu menu(static_cast<float>(okno.getSize().x), static_cast<float>(okno.getSize().y));
   
    Gra gra;
    Wyniki wyniki;
    wyniki.wczytaj("wyniki.txt");
    StanGry stan = StanGry::Menu;

    sf::Font czcionka;
    if (!czcionka.openFromFile("arial.ttf"))
        return 1;
    
    sf::Text napisWyniki(czcionka, "", 30);
    napisWyniki.setPosition({200.f, 150.f});

    sf::Text napisPunkty(czcionka, "Punkty: 0", 24);
    napisPunkty.setPosition({10.f, 10.f});

    sf::Clock zegar;
    while (okno.isOpen())
    {
        float dt = std::min(zegar.restart().asSeconds(), 0.05f);

        while (const std::optional zdarzenie = okno.pollEvent())
        {
            if (zdarzenie->is<sf::Event::Closed>())
                okno.close();

            if (const auto* klawisz = zdarzenie->getIf<sf::Event::KeyPressed>())
            {
                if (stan == StanGry::Menu)
                {
                    if (klawisz->scancode == sf::Keyboard::Scancode::Up)
                        menu.przesunGora();
                    if (klawisz->scancode == sf::Keyboard::Scancode::Down)
                        menu.przesunDol();

                    if (klawisz->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        int wybor = menu.pobierzWybranaPozycje();
                        if (wybor == 0)
                        {
                            gra = Gra();
                            stan = StanGry::Rozgrywka;
                        }
                        else if (wybor == 1)
                        {
                            if (gra.wczytaj("zapis.txt"))
                            {
                                std::cout << "Gra wczytana!" << std::endl;
                                stan = StanGry::Rozgrywka;
                            }
                            else
                            {
                                std::cout << "Nie mozna wczytac zapisu." << std::endl;
                            }
                        }
                        else if (wybor == 2)
                        {
                            napisWyniki.setString("Najlepsze wyniki:\n\n" + wyniki.jakoTekst() +
                                                  "\nEsc - powrot do menu");
                            stan = StanGry::Wyniki;
                        }
                        else if (wybor == 3)
                            stan = StanGry::Wyjscie;
                    }
                }
                else if (stan == StanGry::Rozgrywka)
                {
                    if (klawisz->scancode == sf::Keyboard::Scancode::Escape)
                        stan = StanGry::Menu;

                    if (klawisz->scancode == sf::Keyboard::Scancode::F5)
                    {
                        if (gra.zapisz("zapis.txt"))
                            std::cout << "Gra zapisana!" << std::endl;
                        else
                            std::cout << "Blad zapisu." << std::endl;
                    }
                }
                else if (stan == StanGry::Wyniki)
                {
                    if (klawisz->scancode == sf::Keyboard::Scancode::Escape)
                        stan = StanGry::Menu;
                }
            }
        }

        if (stan == StanGry::Wyjscie)
            okno.close();

        if (stan == StanGry::Rozgrywka)
        {
            gra.aktualizuj(dt);
                        napisPunkty.setString("Punkty: " + std::to_string(gra.pobierzPunkty()) +
                                  "   Poziom: " + std::to_string(gra.pobierzPoziom()));

            if (gra.czyPrzegrana())
            {
                wyniki.dodaj(gra.pobierzPunkty());
                wyniki.zapisz("wyniki.txt");
                napisWyniki.setString("Koniec gry! Twoj wynik: " +
                                      std::to_string(gra.pobierzPunkty()) +
                                      "\n\nNajlepsze wyniki:\n\n" + wyniki.jakoTekst() +
                                      "\nEsc - powrot do menu");
                stan = StanGry::Wyniki;
            }
            else if (gra.czyWygrana())
            {
                gra.nastepnyPoziom();
            }
        }

    okno.clear();
    if (stan == StanGry::Menu)
        menu.rysuj(okno);
    else if (stan == StanGry::Rozgrywka)
    {
        gra.rysuj(okno);
        okno.draw(napisPunkty);
    }
    else if (stan == StanGry::Wyniki)
        okno.draw(napisWyniki);
    okno.display();
    }

    return 0;
}