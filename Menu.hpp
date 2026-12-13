#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Menu
{
public:
    Menu(float szerokosc, float wysokosc);
    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;

    void przesunGora();
    void przesunDol();
    int pobierzWybranaPozycje() const;
    void rysuj(sf::RenderTarget& cel) const;

private:
    void odswiezWyglad();

    static constexpr int LICZBA_POZYCJI = 4;

    sf::Font m_czcionka;
    std::vector<sf::Text> m_pozycje;
    int m_wybrana = 0;
};