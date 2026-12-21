#include "Gra.hpp"
#include "ZapisGry.hpp"
#include "Gracz.hpp"
#include <algorithm>

Gra::Gra()
    : m_gracz({SZEROKOSC_OKNA / 2.f - 25.f, WYSOKOSC_OKNA - 60.f},
              static_cast<float>(SZEROKOSC_OKNA),
              static_cast<float>(WYSOKOSC_OKNA))
{
    stworzWrogow();
}

void Gra::stworzWrogow()
{
    float szerokoscSiatki = (LICZBA_KOLUMN - 1) * ODSTEP + 40.f;
    float startX = (SZEROKOSC_OKNA - szerokoscSiatki) / 2.f;
    float startY = 50.f;

    for (int rzad = 0; rzad < liczbaRzedow(); rzad++)
    {
        for (int kolumna = 0; kolumna < LICZBA_KOLUMN; kolumna++)
        {
            m_wrogowie.emplace_back(
                sf::Vector2f(startX + kolumna * ODSTEP, startY + rzad * 50.f));
        }
    }
}

void Gra::obsluzKlawiature()
{
    int kierunek = 0;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        kierunek -= 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        kierunek += 1;

    m_gracz.ustawKierunek(kierunek);

    int kierunekPion = 0;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        kierunekPion -= 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        kierunekPion += 1;

    m_gracz.ustawKierunekPion(kierunekPion);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) &&
        m_czasDoStrzalu <= 0.f)
    {
        strzel();
        m_czasDoStrzalu = CZAS_MIEDZY_STRZALAMI;
    }
}

void Gra::strzel()
{
    sf::Vector2f pozycjaGracza = m_gracz.pobierzPozycje();
    sf::Vector2f rozmiarGracza = m_gracz.pobierzRozmiar();

    m_pociski.emplace_back(
        sf::Vector2f(pozycjaGracza.x + rozmiarGracza.x / 2.f - 2.5f,
                     pozycjaGracza.y - 15.f));
}

void Gra::aktualizuj(float dt)
{
    m_czasDoStrzalu -= dt;

    obsluzKlawiature();
    m_gracz.aktualizuj(dt);
    aktualizujWrogow(dt);
    sprawdzDotkniecia();
    aktualizujPociski(dt);
}

void Gra::aktualizujWrogow(float dt)
{
    bool dotknietoKrawedzi = false;
    float predkosc = predkoscWrogow();

    for (Wrog& wrog : m_wrogowie)
    {
        wrog.przesun(m_kierunekWrogow * predkosc * dt, 0.f);

        sf::FloatRect granice = wrog.pobierzGranice();
        bool lewaKrawedz = granice.position.x < 0.f && m_kierunekWrogow < 0;
        bool prawaKrawedz =
            granice.position.x + granice.size.x > static_cast<float>(SZEROKOSC_OKNA)
            && m_kierunekWrogow > 0;

        if (lewaKrawedz || prawaKrawedz)
            dotknietoKrawedzi = true;
    }

    if (dotknietoKrawedzi)
    {
        m_kierunekWrogow = -m_kierunekWrogow;
        for (Wrog& wrog : m_wrogowie)
            wrog.przesun(0.f, KROK_W_DOL);
    }
}

void Gra::aktualizujPociski(float dt)
{
    for (Pocisk& pocisk : m_pociski)
        pocisk.aktualizuj(dt);

    for (Pocisk& pocisk : m_pociski)
    {
        if (!pocisk.czyAktywny())
            continue;

        for (auto it = m_wrogowie.begin(); it != m_wrogowie.end(); ++it)
        {
            if (pocisk.pobierzGranice().findIntersection(it->pobierzGranice()))
            {
                m_wrogowie.erase(it);
                pocisk.dezaktywuj();
                m_punkty += PUNKTY_ZA_WROGA;
                break;
            }
        }
    }

    m_pociski.erase(
        std::remove_if(m_pociski.begin(), m_pociski.end(),
                       [](const Pocisk& p) { return !p.czyAktywny(); }),
        m_pociski.end());
}

void Gra::rysuj(sf::RenderTarget& cel) const
{
    m_gracz.rysuj(cel);
    for (const Wrog& wrog : m_wrogowie)
        wrog.rysuj(cel);
    for (const Pocisk& pocisk : m_pociski)
        pocisk.rysuj(cel);
}

bool Gra::zapisz(const std::string& nazwaPliku) const
{
    ZapisGry zapis;
    zapis.przechwyc(m_gracz, m_wrogowie, m_pociski, m_kierunekWrogow, m_punkty, m_poziom);
    return zapis.zapiszDoPliku(nazwaPliku);
}

bool Gra::wczytaj(const std::string& nazwaPliku)
{
    ZapisGry zapis;
    if (!zapis.wczytajZPliku(nazwaPliku))
        return false;

    zapis.zastosuj(m_gracz, m_wrogowie, m_pociski, m_kierunekWrogow, m_punkty, m_poziom);
    m_czasDoStrzalu = 0.f;
    return true;
}

int Gra::pobierzPunkty() const { return m_punkty; }

bool Gra::czyWygrana() const
{
    return m_wrogowie.empty();
}

bool Gra::czyPrzegrana() const
{
    for (const Wrog& wrog : m_wrogowie)
    {
        sf::FloatRect granice = wrog.pobierzGranice();
        if (granice.position.y + granice.size.y >= LINIA_PRZEGRANEJ)
            return true;
    }
    return false;
}

void Gra::nastepnyPoziom()
{
    m_poziom++;
    m_pociski.clear();
    m_wrogowie.clear();
    m_kierunekWrogow = 1;
    stworzWrogow();
}

int Gra::pobierzPoziom() const { return m_poziom; }

int Gra::liczbaRzedow() const
{
    return std::min(POCZATKOWE_RZEDY + m_poziom - 1, MAKS_RZEDOW);
}

float Gra::predkoscWrogow() const
{
    float predkosc = PREDKOSC_START + PRZYROST_PREDKOSCI * (m_poziom - 1);
    predkosc = std::min(predkosc, MAKS_PREDKOSC);

    float wszyscy = static_cast<float>(LICZBA_KOLUMN * liczbaRzedow());
    float zostalo = static_cast<float>(m_wrogowie.size());
    float zestrzelonych = std::max(0.f, wszyscy - zostalo);

    return predkosc * (1.f + zestrzelonych / wszyscy);
}

void Gra::sprawdzDotkniecia()
{
    for (auto it = m_wrogowie.begin(); it != m_wrogowie.end();)
    {
        if (m_gracz.pobierzGranice().findIntersection(it->pobierzGranice()))
        {
            it = m_wrogowie.erase(it);
            m_punkty = std::max(0, m_punkty - KARA_ZA_DOTKNIECIE);
        }
        else
            ++it;
    }
}