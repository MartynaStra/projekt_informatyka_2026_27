// Deklaracja klasy Wrog
#pragma once
#include <SFML/Graphics.hpp>

class Wrog
{
public:
    Wrog(sf::Vector2f pozycja);

    void przesun(float dx, float dy);        // przesuwa wroga o podany odcinek
    void rysuj(sf::RenderTarget& cel) const; // rysuje wroga w podanym oknie

    sf::Vector2f pobierzPozycje() const;
    sf::Vector2f pobierzRozmiar() const;
    sf::FloatRect pobierzGranice() const;    // prostokąt do późniejszych kolizji

private:
    sf::Vector2f m_pozycja;
    sf::Vector2f m_rozmiar;
};