#pragma once

#include <string>

// Zrodlo napiecia stalego z opcjonalna nieujemna rezystancja wewnetrzna.
class zrodlo_napiecia {
public:
    zrodlo_napiecia(std::string nazwa, double napiecie_sem, double rezystancja_wewnetrzna = 0.0);

    std::string pobierz_nazwe() const;
    double pobierz_napiecie() const;
    double pobierz_rezystancje_wewnetrzna() const;

    void ustaw_napiecie(double nowe_napiecie);
    void ustaw_rezystancje_wewnetrzna(double nowa_rezystancja);

private:
    std::string nazwa_;
    double napiecie_sem_;
    double rezystancja_wewnetrzna_;
};