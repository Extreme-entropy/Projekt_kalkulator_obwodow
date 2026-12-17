#include "polaczenia.hpp"
#include "bledy_obwodu.hpp"

#include <cmath>
#include <iomanip>

polaczenie_zlozone::polaczenie_zlozone(std::string nazwa)
    : nazwa_(std::move(nazwa)) {
    if (nazwa_.empty()) {
        throw blad_walidacji("Nazwa polaczenia nie moze byc pusta.");
    }
}

void polaczenie_zlozone::dodaj_element(std::unique_ptr<element_obwodu> element) {
    if (!element) {
        throw blad_walidacji("Nie mozna dodac pustego wskaznika elementu do polaczenia.");
    }
    elementy_.push_back(std::move(element));
}

std::size_t polaczenie_zlozone::liczba_elementow() const {
    return elementy_.size();
}

const std::vector<std::unique_ptr<element_obwodu>>& polaczenie_zlozone::pobierz_elementy() const {
    return elementy_;
}

std::string polaczenie_zlozone::pobierz_nazwe() const {
    return nazwa_;
}

double polaczenie_zlozone::pobierz_napiecie() const {
    return napiecie_;
}

double polaczenie_zlozone::pobierz_prad() const {
    return prad_;
}

double polaczenie_zlozone::pobierz_moc() const {
    return std::abs(napiecie_ * prad_);
}

void polaczenie_zlozone::sprawdz_niepustosc() const {
    if (elementy_.empty()) {
        throw blad_walidacji("Polaczenie '" + nazwa_ + "' nie zawiera zadnych elementow.");
    }
}

double polaczenie_szeregowe::oblicz_rezystancje() const {
    sprawdz_niepustosc();
    double suma = 0.0;
    for (const auto& element : elementy_) {
        suma += element->oblicz_rezystancje();
    }
    return suma;
}

void polaczenie_szeregowe::oblicz_parametry(double napiecie_zaciskowe) {
    if (!std::isfinite(napiecie_zaciskowe)) {
        throw blad_walidacji("Napiecie na polaczeniu szeregowym musi byc liczba skonczona.");
    }
    const double r_zast = oblicz_rezystancje();
    napiecie_ = napiecie_zaciskowe;
    prad_ = napiecie_ / r_zast;

    for (const auto& element : elementy_) {
        const double u_elementu = prad_ * element->oblicz_rezystancje();
        element->oblicz_parametry(u_elementu);
    }
}

void polaczenie_szeregowe::wypisz_wyniki(std::ostream& strumien, int wciecie) const {
    const auto flagi = strumien.flags();
    const auto precyzja = strumien.precision();

    strumien << std::string(wciecie, ' ')
             << "[Szeregowo] " << nazwa_
             << " | R_zast = " << std::fixed << std::setprecision(4) << oblicz_rezystancje() << " Ohm"
             << " | U = " << napiecie_ << " V"
             << " | I = " << prad_ << " A"
             << " | P = " << pobierz_moc() << " W\n";

    strumien.flags(flagi);
    strumien.precision(precyzja);

    for (const auto& element : elementy_) {
        element->wypisz_wyniki(strumien, wciecie + 2);
    }
}

double polaczenie_rownolegle::oblicz_rezystancje() const {
    sprawdz_niepustosc();
    double suma_konduktancji = 0.0;
    for (const auto& element : elementy_) {
        suma_konduktancji += 1.0 / element->oblicz_rezystancje();
    }
    return 1.0 / suma_konduktancji;
}

void polaczenie_rownolegle::oblicz_parametry(double napiecie_zaciskowe) {
    if (!std::isfinite(napiecie_zaciskowe)) {
        throw blad_walidacji("Napiecie na polaczeniu rownoleglym musi byc liczba skonczona.");
    }
    const double r_zast = oblicz_rezystancje();
    napiecie_ = napiecie_zaciskowe;
    prad_ = napiecie_ / r_zast;

    for (const auto& element : elementy_) {
        element->oblicz_parametry(napiecie_zaciskowe);
    }
}

void polaczenie_rownolegle::wypisz_wyniki(std::ostream& strumien, int wciecie) const {
    const auto flagi = strumien.flags();
    const auto precyzja = strumien.precision();

    strumien << std::string(wciecie, ' ')
             << "[Rownoleglo] " << nazwa_
             << " | R_zast = " << std::fixed << std::setprecision(4) << oblicz_rezystancje() << " Ohm"
             << " | U = " << napiecie_ << " V"
             << " | I = " << prad_ << " A"
             << " | P = " << pobierz_moc() << " W\n";

    strumien.flags(flagi);
    strumien.precision(precyzja);

    for (const auto& element : elementy_) {
        element->wypisz_wyniki(strumien, wciecie + 2);
    }
}