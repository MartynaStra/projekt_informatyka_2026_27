#include "Wyniki.hpp"
#include <algorithm>
#include <fstream>
#include <functional>

bool Wyniki::wczytaj(const std::string& nazwaPliku)
{
    std::ifstream plik(nazwaPliku);
    if (!plik.is_open())
        return false;

    std::vector<int> wczytane;
    int punkty;
    while (plik >> punkty)
        wczytane.push_back(punkty);

    m_punkty = wczytane;
    std::sort(m_punkty.begin(), m_punkty.end(), std::greater<int>());
    if (m_punkty.size() > MAKS_WYNIKOW)
        m_punkty.resize(MAKS_WYNIKOW);
    return true;
}

bool Wyniki::zapisz(const std::string& nazwaPliku) const
{
    std::ofstream plik(nazwaPliku);
    if (!plik.is_open())
        return false;

    for (int punkty : m_punkty)
        plik << punkty << "\n";
    return plik.good();
}

void Wyniki::dodaj(int punkty)
{
    m_punkty.push_back(punkty);
    std::sort(m_punkty.begin(), m_punkty.end(), std::greater<int>());
    if (m_punkty.size() > MAKS_WYNIKOW)
        m_punkty.resize(MAKS_WYNIKOW);
}

std::string Wyniki::jakoTekst() const
{
    if (m_punkty.empty())
        return "Brak wynikow";

    std::string tekst;
    for (std::size_t i = 0; i < m_punkty.size(); i++)
        tekst += std::to_string(i + 1) + ". " + std::to_string(m_punkty[i]) + "\n";
    return tekst;
}