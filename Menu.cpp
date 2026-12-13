#include "Menu.hpp"

Menu::Menu(float szerokosc, float wysokosc)
{
    if (!m_czcionka.openFromFile("arial.ttf"))
        return;

    const char* napisy[LICZBA_POZYCJI] = {"Nowa gra", "Wczytaj gre", "Ostatnie wyniki", "Wyjscie"};

    for (int i = 0; i < LICZBA_POZYCJI; i++)
    {
        sf::Text tekst(m_czcionka, napisy[i], 36);
        tekst.setPosition({szerokosc / 3.f,
                           wysokosc / (LICZBA_POZYCJI + 1) * (i + 1)});
        m_pozycje.push_back(tekst);
    }

    odswiezWyglad();
}

void Menu::odswiezWyglad()
{
    for (int i = 0; i < LICZBA_POZYCJI; i++)
    {
        if (i == m_wybrana)
        {
            m_pozycje[i].setFillColor(sf::Color::Cyan);
            m_pozycje[i].setStyle(sf::Text::Bold);
        }
        else
        {
            m_pozycje[i].setFillColor(sf::Color::White);
            m_pozycje[i].setStyle(sf::Text::Regular);
        }
    }
}

void Menu::przesunGora()
{
    m_wybrana--;
    if (m_wybrana < 0)
        m_wybrana = LICZBA_POZYCJI - 1;
    odswiezWyglad();
}

void Menu::przesunDol()
{
    m_wybrana++;
    if (m_wybrana >= LICZBA_POZYCJI)
        m_wybrana = 0;
    odswiezWyglad();
}

int Menu::pobierzWybranaPozycje() const { return m_wybrana; }

void Menu::rysuj(sf::RenderTarget& cel) const
{
    for (const sf::Text& pozycja : m_pozycje)
        cel.draw(pozycja);
}