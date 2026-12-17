#include "bledy_obwodu.hpp"
#include "obwod_dc.hpp"
#include "parser_obwodu.hpp"
#include "polaczenia.hpp"
#include "rezystor.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <string>

// W calym projekcie pomagał mi AI Gemini - merytorycznie i programistycznie 

namespace {

void wyczysc_strumien_wejscia() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Tworzy przykladowy obwod mieszany: R1 szeregowo z rownolegla para (R2 || R3).
void uruchom_przyklad() {
    auto galaz_rownolegla = std::make_unique<polaczenie_rownolegle>("galaz_1");
    galaz_rownolegla->dodaj_element(std::make_unique<rezystor>("R2", 200.0));
    galaz_rownolegla->dodaj_element(std::make_unique<rezystor>("R3", 200.0));

    auto glowna = std::make_unique<polaczenie_szeregowe>("glowna");
    glowna->dodaj_element(std::make_unique<rezystor>("R1", 100.0));
    glowna->dodaj_element(std::move(galaz_rownolegla));

    obwod_dc obwod(zrodlo_napiecia("V1", 12.0, 0.0), std::move(glowna));
    obwod.rozwiaz();
    obwod.wypisz_raport(std::cout);
}

void wczytaj_i_oblicz_z_pliku(const std::string& sciezka) {
    obwod_dc obwod = parser_obwodu::wczytaj_z_pliku(sciezka);
    obwod.rozwiaz();
    obwod.wypisz_raport(std::cout);
}

// Prosty kreator konsolowy pozwalajacy recznie zbudowac polaczenie szeregowe lub rownolegle.
void zbuduj_obwod_recznie() {
    double napiecie = 0.0;
    double r_wew = 0.0;
    int typ = 0;
    int liczba_rezystorow = 0;

    std::cout << "Podaj napiecie zrodla [V]: ";
    if (!(std::cin >> napiecie)) {
        wyczysc_strumien_wejscia();
        throw blad_walidacji("Niepoprawna wartosc napiecia.");
    }

    std::cout << "Podaj rezystancje wewnetrzna zrodla [Ohm] (0 dla idealnego): ";
    if (!(std::cin >> r_wew)) {
        wyczysc_strumien_wejscia();
        throw blad_walidacji("Niepoprawna wartosc rezystancji wewnetrznej.");
    }

    std::cout << "Typ polaczenia (1 - szeregowe, 2 - rownolegle): ";
    if (!(std::cin >> typ) || (typ != 1 && typ != 2)) {
        wyczysc_strumien_wejscia();
        throw blad_walidacji("Wybierz 1 (szeregowe) lub 2 (rownolegle).");
    }

    std::cout << "Ile rezystorow dodac? ";
    if (!(std::cin >> liczba_rezystorow) || liczba_rezystorow <= 0) {
        wyczysc_strumien_wejscia();
        throw blad_walidacji("Liczba rezystorow musi byc dodatnia.");
    }

    std::unique_ptr<polaczenie_zlozone> polaczenie;
    if (typ == 1) {
        polaczenie = std::make_unique<polaczenie_szeregowe>("polaczenie_reczne");
    } else {
        polaczenie = std::make_unique<polaczenie_rownolegle>("polaczenie_reczne");
    }

    for (int i = 1; i <= liczba_rezystorow; ++i) {
        double wartosc_r = 0.0;
        std::cout << "Rezystancja R" << i << " [Ohm]: ";
        if (!(std::cin >> wartosc_r)) {
            wyczysc_strumien_wejscia();
            throw blad_walidacji("Niepoprawna wartosc rezystancji.");
        }
        polaczenie->dodaj_element(std::make_unique<rezystor>("R" + std::to_string(i), wartosc_r));
    }

    obwod_dc obwod(zrodlo_napiecia("V1", napiecie, r_wew), std::move(polaczenie));
    obwod.rozwiaz();
    std::cout << '\n';
    obwod.wypisz_raport(std::cout);
}

void wypisz_menu() {
    std::cout << "\n=== Kalkulator obwodow pradu stalego (v0.1.0) ===\n"
              << "1. Wczytaj i oblicz obwod z pliku\n"
              << "2. Uruchom przykladowy obwod demonstracyjny\n"
              << "3. Zbuduj prosty obwod recznie\n"
              << "0. Zakoncz\n"
              << "Wybierz opcje: ";
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc >= 2) {
        try {
            wczytaj_i_oblicz_z_pliku(argv[1]);
            return 0;
        } catch (const blad_obwodu& blad) {
            std::cerr << blad.what() << '\n';
            return 1;
        }
    }

    while (true) {
        wypisz_menu();
        int opcja = -1;
        if (!(std::cin >> opcja)) {
            if (std::cin.eof()) {
                return 0;
            }
            wyczysc_strumien_wejscia();
            std::cout << "Niepoprawny wybor. Wpisz liczbe od 0 do 3.\n";
            continue;
        }
        wyczysc_strumien_wejscia();

        if (opcja == 0) {
            std::cout << "Do zobaczenia!\n";
            return 0;
        }

        try {
            if (opcja == 1) {
                std::string sciezka;
                std::cout << "Podaj sciezke do pliku z obwodem: ";
                std::getline(std::cin, sciezka);
                std::cout << '\n';
                wczytaj_i_oblicz_z_pliku(sciezka);
            } else if (opcja == 2) {
                std::cout << '\n';
                uruchom_przyklad();
            } else if (opcja == 3) {
                zbuduj_obwod_recznie();
            } else {
                std::cout << "Nieznana opcja menu.\n";
            }
        } catch (const blad_obwodu& blad) {
            std::cerr << "\n[BLAD] " << blad.what() << '\n';
        }
    }
}