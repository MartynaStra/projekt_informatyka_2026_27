#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Gracz.hpp"
#include "Wrog.hpp"
#include "Pocisk.hpp"

class ZapisGry
{
public:
    void przechwyc(const Gracz& gracz, const std::vector<Wrog>& wrogowie, const std::vector<Pocisk>& pociski,
                int kierunekWrogow, int punkty);

    void zastosuj(Gracz& gracz, std::vector<Wrog>& wrogowie, std::vector<Pocisk>& pociski,
                int& kierunekWrogow, int& punkty) const;

    bool zapiszDoPliku(const std::string& nazwaPliku) const;
    bool wczytajZPliku(const std::string& nazwaPliku);

private:
    sf::Vector2f m_pozycjaGracza;
    int m_punkty = 0;
    int m_kierunekWrogow = 1;
    std::vector<sf::Vector2f> m_pozycjeWrogow;
    std::vector<sf::Vector2f> m_pozycjePociskow;
};