# Kalkulator obwodów prądu stałego (DC)

Aplikacja konsolowa w języku C++ (C++17) do modelowania i rozwiązywania obwodów prądu stałego złożonych ze źródła napięcia (idealnego lub z rezystancją wewnętrzną) oraz dowolnie zagnieżdżonych połączeń szeregowych i równoległych rezystorów.

W projekcie pomagało mi AI Gemini w zakresie programistycznym oraz merytorycznym.

## 1. Funkcjonalności (v0.1.0)
- Wyznaczanie rezystancji zastępczej dowolnie zagnieżdżonych sieci szeregowo-równoległych.
- Obliczanie prądu całkowitego, napięcia zaciskowego źródła oraz spadków napięć, prądów i mocy na każdym elemencie.
- Wczytywanie definicji obwodu z pliku tekstowego (`.txt`) wraz z walidacją składni i podawaniem numeru linii błędu.
- Dwa tryby pracy: interaktywne menu konsolowe oraz bezpośrednie uruchomienie z parametrem ścieżki pliku.

### Format pliku obwodu
```text
# Komentarz
ZRODLO V1 12.0        # opcjonalnie trzeci parametr: rezystancja wewnetrzna [Ohm]
SZEREGOWO glowna {
    REZYSTOR R1 100.0
    ROWNOLEGLO galaz_1 {
        REZYSTOR R2 200.0
        REZYSTOR R3 200.0
    }
}