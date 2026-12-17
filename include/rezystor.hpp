#pragma once

#include "element_obwodu.hpp"
#include <string>

// Lisc w strukturze obwodu reprezentujacy pojedynczy rezystor liniowy o dodatniej rezystancji.
class rezystor : public element_obwodu {
public:
    rezystor(std::string nazwa, double rezystancja);

    std::string pobierz_nazwe() const override;
    double oblicz_rezystancje() const override;
    void oblicz_parametry(double napiecie_zaciskowe) override;

    double pobierz_napiecie() const override;
    double pobierz_prad() const override;
    double pobierz_moc() const override;

    void ustaw_rezystancje(double nowa_rezystancja);
    void wypisz_wyniki(std::ostream& strumien, int wciecie = 0) const override;

private:
    std::string nazwa_;
    double rezystancja_;
    double napiecie_ = 0.0;
    double prad_ = 0.0;
};