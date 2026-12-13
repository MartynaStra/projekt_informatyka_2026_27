#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Gracz.hpp"
#include "Wrog.hpp"
#include "Pocisk.hpp"

class Gra
{
public:
    Gra();
    void aktualizuj(float dt);
    void rysuj(sf::RenderTarget& cel) const;
    bool zapisz(const std::string& nazwaPliku) const;
    bool wczytaj(const std::string& nazwaPliku);
    int pobierzPunkty() const;
    bool czyWygrana() const;
    bool czyPrzegrana() const;
    void nastepnyPoziom();
    int pobierzPoziom() const;

private:
    void obsluzKlawiature();
    void stworzWrogow();                 
    void aktualizujWrogow(float dt);     
    void strzel();   
    void aktualizujPociski(float dt);
    
    static constexpr int PUNKTY_ZA_WROGA = 10;

    static constexpr unsigned SZEROKOSC_OKNA = 800;
    static constexpr unsigned WYSOKOSC_OKNA = 600;

    static constexpr int LICZBA_KOLUMN = 8;
    static constexpr int LICZBA_RZEDOW = 4;
    static constexpr float ODSTEP = 60.f;           
    static constexpr float PREDKOSC_WROGOW = 80.f; 
    static constexpr float KROK_W_DOL = 20.f;       

    static constexpr float CZAS_MIEDZY_STRZALAMI = 0.4f;

    Gracz m_gracz;
    std::vector<Wrog> m_wrogowie;
    std::vector<Pocisk> m_pociski;
    int m_kierunekWrogow = 1; 
    int m_punkty = 0;
    int m_poziom = 1;
    float m_czasDoStrzalu = 0.f;
};