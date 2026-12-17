#pragma once

#include <ostream>
#include <string>

// Abstrakcyjny interfejs bazowy reprezentujacy dowolny pasywny element lub podgrupe w obwodzie DC.
class element_obwodu {
public:
    virtual ~element_obwodu() = default;

    virtual std::string pobierz_nazwe() const = 0;
    virtual double oblicz_rezystancje() const = 0;
    virtual void oblicz_parametry(double napiecie_zaciskowe) = 0;

    virtual double pobierz_napiecie() const = 0;
    virtual double pobierz_prad() const = 0;
    virtual double pobierz_moc() const = 0;

    virtual void wypisz_wyniki(std::ostream& strumien, int wciecie = 0) const = 0;
};