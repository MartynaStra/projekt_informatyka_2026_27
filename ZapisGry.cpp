#include "ZapisGry.hpp"
#include <fstream>

namespace
{
    constexpr int MAKSYMALNA_LICZBA_OBIEKTOW = 10000;

    bool wczytajListe(std::ifstream& plik, const std::string& oczekiwanaEtykieta,
                      std::vector<sf::Vector2f>& wynik)
    {
        std::string etykieta;
        int liczba = 0;
        if (!(plik >> etykieta >> liczba) || etykieta != oczekiwanaEtykieta)
            return false;
        if (liczba < 0 || liczba > MAKSYMALNA_LICZBA_OBIEKTOW)
            return false;

        wynik.clear();
        for (int i = 0; i < liczba; i++)
        {
            sf::Vector2f pozycja;
            if (!(plik >> pozycja.x >> pozycja.y))
                return false;
            wynik.push_back(pozycja);
        }
        return true;
    }
}

void ZapisGry::przechwyc(const Gracz& gracz, const std::vector<Wrog>& wrogowie, const std::vector<Pocisk>& pociski,
                         int kierunekWrogow, int punkty, int poziom)
{
    m_pozycjaGracza = gracz.pobierzPozycje();
    m_kierunekWrogow = kierunekWrogow;
    m_punkty = punkty;
    m_poziom = poziom;

    m_pozycjeWrogow.clear();
    for (const Wrog& wrog : wrogowie)
        m_pozycjeWrogow.push_back(wrog.pobierzPozycje());

    m_pozycjePociskow.clear();
    for (const Pocisk& pocisk : pociski)
        m_pozycjePociskow.push_back(pocisk.pobierzGranice().position);
}

void ZapisGry::zastosuj(Gracz& gracz, std::vector<Wrog>& wrogowie, std::vector<Pocisk>& pociski,
                        int& kierunekWrogow, int& punkty, int& poziom) const
{
    gracz.ustawPozycje(m_pozycjaGracza);
    kierunekWrogow = m_kierunekWrogow;
    punkty = m_punkty;
    poziom = m_poziom;

    wrogowie.clear();
    for (const sf::Vector2f& pozycja : m_pozycjeWrogow)
        wrogowie.emplace_back(pozycja);

    pociski.clear();
    for (const sf::Vector2f& pozycja : m_pozycjePociskow)
        pociski.emplace_back(pozycja);
}

bool ZapisGry::zapiszDoPliku(const std::string& nazwaPliku) const
{
    std::ofstream plik(nazwaPliku);
    if (!plik.is_open())
        return false;

    plik << "GRACZ " << m_pozycjaGracza.x << " " << m_pozycjaGracza.y << "\n";
    plik << "KIERUNEK_WROGOW " << m_kierunekWrogow << "\n";
    plik << "PUNKTY " << m_punkty << "\n";
    plik << "POZIOM " << m_poziom << "\n";

    plik << "WROGOWIE " << m_pozycjeWrogow.size() << "\n";
    for (const sf::Vector2f& pozycja : m_pozycjeWrogow)
        plik << pozycja.x << " " << pozycja.y << "\n";

    plik << "POCISKI " << m_pozycjePociskow.size() << "\n";
    for (const sf::Vector2f& pozycja : m_pozycjePociskow)
        plik << pozycja.x << " " << pozycja.y << "\n";

    return plik.good();
}

bool ZapisGry::wczytajZPliku(const std::string& nazwaPliku)
{
    std::ifstream plik(nazwaPliku);
    if (!plik.is_open())
        return false;

    std::string etykieta;
    sf::Vector2f pozycjaGracza;
    int kierunek = 0;
    int punkty = 0;
    int poziom = 1;

    if (!(plik >> etykieta >> pozycjaGracza.x >> pozycjaGracza.y) || etykieta != "GRACZ")
        return false;
    if (!(plik >> etykieta >> kierunek) || etykieta != "KIERUNEK_WROGOW")
        return false;
    if (kierunek != 1 && kierunek != -1)
        return false;
    if (!(plik >> etykieta >> punkty) || etykieta != "PUNKTY" || punkty < 0)
        return false;
    if (!(plik >> etykieta >> poziom) || etykieta != "POZIOM" || poziom < 1)
        return false;

    std::vector<sf::Vector2f> wrogowie;
    std::vector<sf::Vector2f> pociski;
    if (!wczytajListe(plik, "WROGOWIE", wrogowie))
        return false;
    if (!wczytajListe(plik, "POCISKI", pociski))
        return false;

    m_pozycjaGracza = pozycjaGracza;
    m_kierunekWrogow = kierunek;
    m_pozycjeWrogow = wrogowie;
    m_pozycjePociskow = pociski;
    m_punkty = punkty;
    m_poziom = poziom;
    return true;
}