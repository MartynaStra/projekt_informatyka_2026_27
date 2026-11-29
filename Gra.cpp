#include "Gra.hpp"
#include <algorithm>
#include <optional>

Gra::Gra()
    : m_okno(sf::VideoMode({SZEROKOSC_OKNA, WYSOKOSC_OKNA}), "Space Invaders"),
      m_gracz({SZEROKOSC_OKNA / 2.f - 25.f, WYSOKOSC_OKNA - 60.f},
              static_cast<float>(SZEROKOSC_OKNA))
{
    m_okno.setFramerateLimit(60);
    stworzWrogow();
}

void Gra::stworzWrogow()
{
    float szerokoscSiatki = (LICZBA_KOLUMN - 1) * ODSTEP + 40.f;
    float startX = (SZEROKOSC_OKNA - szerokoscSiatki) / 2.f;
    float startY = 50.f;

    for (int rzad = 0; rzad < LICZBA_RZEDOW; rzad++)
    {
        for (int kolumna = 0; kolumna < LICZBA_KOLUMN; kolumna++)
        {
            m_wrogowie.emplace_back(
                sf::Vector2f(startX + kolumna * ODSTEP, startY + rzad * 50.f));
        }
    }
}

void Gra::uruchom()
{
    sf::Clock zegar;
    while (m_okno.isOpen())
    {
        
        float dt = std::min(zegar.restart().asSeconds(), 0.05f);

        obsluzZdarzenia();
        aktualizuj(dt);
        rysuj();
    }
}

void Gra::obsluzZdarzenia()
{
    while (const std::optional zdarzenie = m_okno.pollEvent())
    {
        if (zdarzenie->is<sf::Event::Closed>())
            m_okno.close();

        if (const auto* klawisz = zdarzenie->getIf<sf::Event::KeyPressed>())
        {
            if (klawisz->scancode == sf::Keyboard::Scancode::Escape)
                m_okno.close();
        }
    }

    int kierunek = 0;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        kierunek -= 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        kierunek += 1;

    m_gracz.ustawKierunek(kierunek);
}

void Gra::aktualizuj(float dt)
{
    m_gracz.aktualizuj(dt);
    aktualizujWrogow(dt);
}

void Gra::aktualizujWrogow(float dt)
{
    bool dotknietoKrawedzi = false;

    for (Wrog& wrog : m_wrogowie)
    {
        wrog.przesun(m_kierunekWrogow * PREDKOSC_WROGOW * dt, 0.f);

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

void Gra::rysuj()
{
    m_okno.clear(sf::Color::Black);
    m_gracz.rysuj(m_okno);
    for (const Wrog& wrog : m_wrogowie)
        wrog.rysuj(m_okno);
    m_okno.display();
}