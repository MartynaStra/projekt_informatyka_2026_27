#pragma once
#include <string>
#include <vector>

class Wyniki
{
public:
    bool wczytaj(const std::string& nazwaPliku);
    bool zapisz(const std::string& nazwaPliku) const;
    void dodaj(int punkty);
    std::string jakoTekst() const;

private:
    static constexpr std::size_t MAKS_WYNIKOW = 5;
    std::vector<int> m_punkty;
};