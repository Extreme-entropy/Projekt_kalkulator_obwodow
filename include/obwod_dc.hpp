#pragma once

#include "element_obwodu.hpp"
#include "zrodlo_napiecia.hpp"
#include <memory>
#include <ostream>

// Kompletny obwod pradu stalego laczacy zrodlo napiecia z siecia elementow pasywnych.
class obwod_dc {
public:
    obwod_dc(zrodlo_napiecia zrodlo, std::unique_ptr<element_obwodu> obciazenie);

    double oblicz_rezystancje_obciazenia() const;
    double oblicz_rezystancje_calkowita() const;
    void rozwiaz();

    double pobierz_prad_calkowity() const;
    double pobierz_napiecie_zaciskowe() const;
    double pobierz_moc_calkowita() const;
    bool czy_rozwiazany() const;

    const zrodlo_napiecia& pobierz_zrodlo() const;
    const element_obwodu& pobierz_obciazenie() const;

    void wypisz_raport(std::ostream& strumien) const;

private:
    void sprawdz_czy_rozwiazany() const;

    zrodlo_napiecia zrodlo_;
    std::unique_ptr<element_obwodu> obciazenie_;
    double prad_calkowity_ = 0.0;
    double napiecie_zaciskowe_ = 0.0;
    bool rozwiazany_ = false;
};