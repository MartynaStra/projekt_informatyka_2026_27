# projekt_informatyka_2026_27

Autor: Martyna Strapczuk 
Laboratorium informatyki 2026/27

Prosta gra w stylu Space Invaders napisana w C++ z użyciem biblioteki SFML 3. 
Sterowalny zielony statek, strzela do czerwonych wrogów, które próbują zejść na sam dół ekranu.




A ZATEM JAK GRAĆ?
Na początku należy pobrać pliki i kliknąć run.but, odczekać chwilę i powinno pojawić się menu.

-> MENU:
↑ / ↓	wybór pozycji
Enter	zatwierdzenie
Dostępne pozycje: Nowa gra, Wczytaj grę, Ostatnie wyniki (5 najlepszych), Wyjście.

-> NOWA GRA/ROZGRYWKA:
← / → lub A / D
    ruch w lewo i w prawo
↑ / ↓ lub W / S	
    ruch w górę i w dół (dotyczy tylko ruchu w dolnej połowie ekranu)
Spacja	
    strzał (przytrzymanie strzela co 0,4 s)
F5	
    zapis gry
Esc	
    powrót do menu (niezapisany postęp przepada)

-> WCZYTAJ GRĘ:
Otwiera ostatnio zapisaną klatkę i na niej toczy się gra.

-> OSTATNIE WYNIKI
Na ekranie wyników klawisz Esc wraca do menu.




A JAKIE SĄ ZASADY?

Za każdego zestrzelonego wroga dostajesz 10 punktów.
Zderzenie statku z wrogiem usuwa wroga, ale odejmuje 20 punktów (wynik nie spada poniżej zera).
Wrogowie poruszają się w bok, a po dotknięciu krawędzi schodzą w dół.
Im mniej wrogów zostaje, tym szybciej się poruszają.
Po zniszczeniu wszystkich zaczyna się następny poziom: wrogowie są szybsi i mają o jeden rząd więcej (od 4 do maksymalnie 8).
Gra kończy się, gdy wróg dotrze do dołu ekranu. Wynik trafia wtedy na listę najlepszych.




A CO SIĘ ZNAJDUJE W PLIKACH?

main.cpp 
    - Tworzy okno, zawiera główną pętlę programu i przełącza między menu, rozgrywką i wynikami.
Gra.hpp / Gra.cpp	
    - Logika rozgrywki: sterowanie, strzelanie, ruch wrogów, kolizje, punkty i poziomy.
Gracz.hpp / Gracz.cpp	
    - Statek gracza: ruch w granicach planszy i rysowanie.
Wrog.hpp / Wrog.cpp	
    - Pojedynczy wróg: przesuwanie i rysowanie.
Pocisk.hpp / Pocisk.cpp	
    - Mechanika pocisku.
Menu.hpp / Menu.cpp	
    - Menu główne.
Wyniki.hpp / Wyniki.cpp	
    - Lista 5 najlepszych wyników, jej odczyt i zapis.
ZapisGry.hpp / ZapisGry.cpp	
    - Zapisywanie i wczytywanie stanu gry.
run.bat	
    - Skrypt kompilujący i uruchamiający grę.