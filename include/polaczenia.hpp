
#pragma once

#include "element_obwodu.hpp"
#include <memory>
#include <string>
#include <vector>

// Klasa bazowa dla polaczen zlozonych realizujaca wzorzec kompozytu dla podelementow obwodu.
class polaczenie_zlozone : public element_obwodu {
public:
    explicit polaczenie_zlozone(std::string nazwa);

    void dodaj_element(std::unique_ptr<element_obwodu> element);
    std::size_t liczba_elementow() const;
    const std::vector<std::unique_ptr<element_obwodu>>& pobierz_elementy() const;

    std::string pobierz_nazwe() const override;
    double pobierz_napiecie() const override;
    double pobierz_prad() const override;
    double pobierz_moc() const override;

protected:
    void sprawdz_niepustosc() const;

    std::string nazwa_;
    std::vector<std::unique_ptr<element_obwodu>> elementy_;
    double napiecie_ = 0.0;
    double prad_ = 0.0;
};

// Polaczenie szeregowe: rezystancje sie sumuja, a przez wszystkie elementy plynie ten sam prad.
class polaczenie_szeregowe : public polaczenie_zlozone {
public:
    using polaczenie_zlozone::polaczenie_zlozone;

    double oblicz_rezystancje() const override;
    void oblicz_parametry(double napiecie_zaciskowe) override;
    void wypisz_wyniki(std::ostream& strumien, int wciecie = 0) const override;
};

// Polaczenie rownolegle: sumuja sie konduktancje (1/R), a na kazdej galezi panuje to samo napiecie.
class polaczenie_rownolegle : public polaczenie_zlozone {
public:
    using polaczenie_zlozone::polaczenie_zlozone;

    double oblicz_rezystancje() const override;
    void oblicz_parametry(double napiecie_zaciskowe) override;
    void wypisz_wyniki(std::ostream& strumien, int wciecie = 0) const override;
};