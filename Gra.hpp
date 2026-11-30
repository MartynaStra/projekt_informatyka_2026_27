#include <SFML/Graphics.hpp>
#include <vector>
#include "Gracz.hpp"
#include "Wrog.hpp"

class Gra
{
public:
    Gra();
    void uruchom(); 

private:
    void obsluzZdarzenia();
    void aktualizuj(float dt);
    void rysuj();

    void stworzWrogow();                 
    void aktualizujWrogow(float dt);     

    static constexpr unsigned SZEROKOSC_OKNA = 800;
    static constexpr unsigned WYSOKOSC_OKNA = 600;

    // ustawienia wrogów
    static constexpr int LICZBA_KOLUMN = 8;
    static constexpr int LICZBA_RZEDOW = 4;
    static constexpr float ODSTEP = 60.f;           
    static constexpr float PREDKOSC_WROGOW = 80.f; 
    static constexpr float KROK_W_DOL = 20.f;       

    sf::RenderWindow m_okno;
    Gracz m_gracz;
    std::vector<Wrog> m_wrogowie;
    std::vector<Pocisk> m_pociski;
    int m_kierunekWrogow = 1; 
};