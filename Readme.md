# Zgadnij liczbę (C++17)

Konsolowa gra „Zgadnij liczbę” napisana w **C++** 

## Funkcje
- **Trzy poziomy trudności:** łatwy (`1–50`, max 10 prób), średni (`1–100`, max 7 prób) oraz trudny (`1–250`, max 8 prób).
- **Licznik prób i podpowiedzi:** śledzenie liczby prób, pozostałych szans oraz podpowiedź o parzystości liczby od 3. próby.
- **Walidacja wejścia:** obsługa niepoprawnych znaków oraz liczb spoza zakresu.
- **Tablica TOP 5 (`highscores.txt`):** zapisywanie i wczytywanie najlepszych wyników (od najmniejszej liczby prób).
- **Tryb powtórki:** możliwość zagrania kolejnej rundy bez ponownego uruchamiania programu.

## Kompilacja i uruchomienie (Windows / `g++`)

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o gra
.\gra.exe