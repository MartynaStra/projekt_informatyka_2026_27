// klasy Wrog: przesuwanie i rysowanie


#include "Wrog.hpp"

Wrog::Wrog(sf::Vector2f pozycja)
    : m_pozycja(pozycja),
      m_rozmiar({40.f, 30.f})
{
}

void Wrog::przesun(float dx, float dy)
{
    m_pozycja.x += dx;
    m_pozycja.y += dy;
}

void Wrog::rysuj(sf::RenderTarget& cel) const
{
    sf::RectangleShape ksztalt(m_rozmiar);
    ksztalt.setPosition(m_pozycja);
    ksztalt.setFillColor(sf::Color::Red);
    cel.draw(ksztalt);
}

sf::Vector2f Wrog::pobierzPozycje() const { return m_pozycja; }
sf::Vector2f Wrog::pobierzRozmiar() const { return m_rozmiar; }

sf::FloatRect Wrog::pobierzGranice() const
{
    return sf::FloatRect(m_pozycja, m_rozmiar);
}