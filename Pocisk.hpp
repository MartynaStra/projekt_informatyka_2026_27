#pragma once
#include <SFML/Graphics.hpp>

class Pocisk
{
public:
    Pocisk(sf::Vector2f pozycja);

    void aktualizuj(float dt);              
    void rysuj(sf::RenderTarget& cel) const; 

    void dezaktywuj();                    
    bool czyAktywny() const;

    sf::FloatRect pobierzGranice() const;   

private:
    static constexpr float PREDKOSC = 400.f;

    sf::Vector2f m_pozycja;
    sf::Vector2f m_rozmiar;
    bool m_aktywny = true;
};