#include "zrodlo_napiecia.hpp"
#include "bledy_obwodu.hpp"

#include <cmath>

zrodlo_napiecia::zrodlo_napiecia(std::string nazwa, double napiecie_sem, double rezystancja_wewnetrzna)
    : nazwa_(std::move(nazwa)), napiecie_sem_(0.0), rezystancja_wewnetrzna_(0.0) {
    if (nazwa_.empty()) {
        throw blad_walidacji("Nazwa zrodla napiecia nie moze byc pusta.");
    }
    ustaw_napiecie(napiecie_sem);
    ustaw_rezystancje_wewnetrzna(rezystancja_wewnetrzna);
}

std::string zrodlo_napiecia::pobierz_nazwe() const {
    return nazwa_;
}

double zrodlo_napiecia::pobierz_napiecie() const {
    return napiecie_sem_;
}

double zrodlo_napiecia::pobierz_rezystancje_wewnetrzna() const {
    return rezystancja_wewnetrzna_;
}

void zrodlo_napiecia::ustaw_napiecie(double nowe_napiecie) {
    if (!std::isfinite(nowe_napiecie)) {
        throw blad_walidacji("Napiecie zrodla musi byc liczba skonczona.");
    }
    napiecie_sem_ = nowe_napiecie;
}

void zrodlo_napiecia::ustaw_rezystancje_wewnetrzna(double nowa_rezystancja) {
    if (!std::isfinite(nowa_rezystancja) || nowa_rezystancja < 0.0) {
        throw blad_walidacji("Rezystancja wewnetrzna zrodla nie moze byc ujemna.");
    }
    rezystancja_wewnetrzna_ = nowa_rezystancja;
}