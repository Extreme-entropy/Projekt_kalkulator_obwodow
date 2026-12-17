#include "rezystor.hpp"
#include "bledy_obwodu.hpp"

#include <cmath>
#include <iomanip>

rezystor::rezystor(std::string nazwa, double rezystancja)
    : nazwa_(std::move(nazwa)), rezystancja_(0.0) {
    if (nazwa_.empty()) {
        throw blad_walidacji("Nazwa rezystora nie moze byc pusta.");
    }
    ustaw_rezystancje(rezystancja);
}

std::string rezystor::pobierz_nazwe() const {
    return nazwa_;
}

double rezystor::oblicz_rezystancje() const {
    return rezystancja_;
}

void rezystor::oblicz_parametry(double napiecie_zaciskowe) {
    if (!std::isfinite(napiecie_zaciskowe)) {
        throw blad_walidacji("Napiecie na rezystorze musi byc liczba skonczona.");
    }
    napiecie_ = napiecie_zaciskowe;
    prad_ = napiecie_ / rezystancja_;
}

double rezystor::pobierz_napiecie() const {
    return napiecie_;
}

double rezystor::pobierz_prad() const {
    return prad_;
}

double rezystor::pobierz_moc() const {
    return std::abs(napiecie_ * prad_);
}

void rezystor::ustaw_rezystancje(double nowa_rezystancja) {
    if (!std::isfinite(nowa_rezystancja) || nowa_rezystancja <= 0.0) {
        throw blad_walidacji("Rezystancja musi byc dodatnia liczba skonczona.");
    }
    rezystancja_ = nowa_rezystancja;
}

void rezystor::wypisz_wyniki(std::ostream& strumien, int wciecie) const {
    const auto flagi = strumien.flags();
    const auto precyzja = strumien.precision();

    strumien << std::string(wciecie, ' ')
             << "[Rezystor] " << nazwa_
             << " | R = " << std::fixed << std::setprecision(4) << rezystancja_ << " Ohm"
             << " | U = " << napiecie_ << " V"
             << " | I = " << prad_ << " A"
             << " | P = " << pobierz_moc() << " W\n";

    strumien.flags(flagi);
    strumien.precision(precyzja);
}