#include "Pocisk.hpp"

Pocisk::Pocisk(sf::Vector2f pozycja)
    : m_pozycja(pozycja),
      m_rozmiar({5.f, 15.f})
{
}

void Pocisk::aktualizuj(float dt)
{
    m_pozycja.y -= PREDKOSC * dt;

    if (m_pozycja.y + m_rozmiar.y < 0.f)
        m_aktywny = false;
}

void Pocisk::rysuj(sf::RenderTarget& cel) const
{
    sf::RectangleShape ksztalt(m_rozmiar);
    ksztalt.setPosition(m_pozycja);
    ksztalt.setFillColor(sf::Color::Yellow);
    cel.draw(ksztalt);
}

void Pocisk::dezaktywuj() { m_aktywny = false; }
bool Pocisk::czyAktywny() const { return m_aktywny; }

sf::FloatRect Pocisk::pobierzGranice() const
{
    return sf::FloatRect(m_pozycja, m_rozmiar);
}