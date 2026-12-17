#include "obwod_dc.hpp"
#include "bledy_obwodu.hpp"

#include <cmath>
#include <iomanip>

obwod_dc::obwod_dc(zrodlo_napiecia zrodlo, std::unique_ptr<element_obwodu> obciazenie)
    : zrodlo_(std::move(zrodlo)), obciazenie_(std::move(obciazenie)) {
    if (!obciazenie_) {
        throw blad_walidacji("Obwod musi zawierac co najmniej jeden element obciazenia.");
    }
}

double obwod_dc::oblicz_rezystancje_obciazenia() const {
    return obciazenie_->oblicz_rezystancje();
}

double obwod_dc::oblicz_rezystancje_calkowita() const {
    return zrodlo_.pobierz_rezystancje_wewnetrzna() + obciazenie_->oblicz_rezystancje();
}

void obwod_dc::rozwiaz() {
    const double r_obc = obciazenie_->oblicz_rezystancje();
    const double r_calk = zrodlo_.pobierz_rezystancje_wewnetrzna() + r_obc;

    prad_calkowity_ = zrodlo_.pobierz_napiecie() / r_calk;
    napiecie_zaciskowe_ = prad_calkowity_ * r_obc;
    obciazenie_->oblicz_parametry(napiecie_zaciskowe_);
    rozwiazany_ = true;
}

double obwod_dc::pobierz_prad_calkowity() const {
    sprawdz_czy_rozwiazany();
    return prad_calkowity_;
}

double obwod_dc::pobierz_napiecie_zaciskowe() const {
    sprawdz_czy_rozwiazany();
    return napiecie_zaciskowe_;
}

double obwod_dc::pobierz_moc_calkowita() const {
    sprawdz_czy_rozwiazany();
    return std::abs(zrodlo_.pobierz_napiecie() * prad_calkowity_);
}

bool obwod_dc::czy_rozwiazany() const {
    return rozwiazany_;
}

const zrodlo_napiecia& obwod_dc::pobierz_zrodlo() const {
    return zrodlo_;
}

const element_obwodu& obwod_dc::pobierz_obciazenie() const {
    return *obciazenie_;
}

void obwod_dc::wypisz_raport(std::ostream& strumien) const {
    sprawdz_czy_rozwiazany();
    const auto flagi = strumien.flags();
    const auto precyzja = strumien.precision();

    strumien << "=== RAPORT ANALIZY OBWODU DC ===\n"
             << std::fixed << std::setprecision(4)
             << "Zrodlo: " << zrodlo_.pobierz_nazwe()
             << " | E = " << zrodlo_.pobierz_napiecie() << " V"
             << " | R_wew = " << zrodlo_.pobierz_rezystancje_wewnetrzna() << " Ohm\n"
             << "Rezystancja obciazenia (R_zast): " << oblicz_rezystancje_obciazenia() << " Ohm\n"
             << "Rezystancja calkowita:           " << oblicz_rezystancje_calkowita() << " Ohm\n"
             << "Napiecie na zaciskach zrodla:    " << napiecie_zaciskowe_ << " V\n"
             << "Prad calkowity (I_calk):         " << prad_calkowity_ << " A\n"
             << "Moc oddawana przez zrodlo:       " << pobierz_moc_calkowita() << " W\n"
             << "--- Rozklad na elementy ---\n";

    strumien.flags(flagi);
    strumien.precision(precyzja);

    obciazenie_->wypisz_wyniki(strumien, 0);
}

void obwod_dc::sprawdz_czy_rozwiazany() const {
    if (!rozwiazany_) {
        throw blad_obwodu("Obwod nie zostal jeszcze rozwiazany. Wywolaj rozwiaz() przed odczytem wynikow.");
    }
}