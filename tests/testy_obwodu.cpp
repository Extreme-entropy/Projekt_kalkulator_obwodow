#include <gtest/gtest.h>

#include "bledy_obwodu.hpp"
#include "obwod_dc.hpp"
#include "parser_obwodu.hpp"
#include "polaczenia.hpp"
#include "rezystor.hpp"
#include "zrodlo_napiecia.hpp"

#include <limits>
#include <sstream>

// --- Testy klasy rezystor ---

TEST(testy_rezystora, oblicza_prad_i_moc_poprawnie) {
    rezystor r1("R1", 100.0);
    r1.oblicz_parametry(10.0);

    EXPECT_DOUBLE_EQ(r1.oblicz_rezystancje(), 100.0);
    EXPECT_DOUBLE_EQ(r1.pobierz_napiecie(), 10.0);
    EXPECT_NEAR(r1.pobierz_prad(), 0.1, 1e-9);
    EXPECT_NEAR(r1.pobierz_moc(), 1.0, 1e-9);
}

TEST(testy_rezystora, odrzuca_bledne_parametry) {
    EXPECT_THROW(rezystor("", 10.0), blad_walidacji);
    EXPECT_THROW(rezystor("R1", 0.0), blad_walidacji);
    EXPECT_THROW(rezystor("R1", -50.0), blad_walidacji);
    EXPECT_THROW(rezystor("R1", std::numeric_limits<double>::infinity()), blad_walidacji);

    rezystor poprawny("R2", 50.0);
    EXPECT_THROW(poprawny.ustaw_rezystancje(-1.0), blad_walidacji);
    EXPECT_THROW(poprawny.oblicz_parametry(std::numeric_limits<double>::quiet_NaN()), blad_walidacji);
}

// --- Testy klasy zrodlo_napiecia ---

TEST(testy_zrodla, przechowuje_i_waliduje_dane) {
    zrodlo_napiecia zrodlo("V1", 12.0, 0.5);
    EXPECT_EQ(zrodlo.pobierz_nazwe(), "V1");
    EXPECT_DOUBLE_EQ(zrodlo.pobierz_napiecie(), 12.0);
    EXPECT_DOUBLE_EQ(zrodlo.pobierz_rezystancje_wewnetrzna(), 0.5);

    EXPECT_THROW(zrodlo_napiecia("", 12.0), blad_walidacji);
    EXPECT_THROW(zrodlo_napiecia("V2", 12.0, -0.1), blad_walidacji);
    EXPECT_THROW(zrodlo_napiecia("V3", std::numeric_limits<double>::quiet_NaN()), blad_walidacji);
}

// --- Testy polaczen (szeregowe i rownolegle) ---

TEST(testy_polaczen, szeregowe_sumuje_rezystancje_i_dzieli_napiecie) {
    polaczenie_szeregowe szereg("S1");
    szereg.dodaj_element(std::make_unique<rezystor>("R1", 100.0));
    szereg.dodaj_element(std::make_unique<rezystor>("R2", 300.0));

    EXPECT_DOUBLE_EQ(szereg.oblicz_rezystancje(), 400.0);
    szereg.oblicz_parametry(20.0);

    EXPECT_NEAR(szereg.pobierz_prad(), 0.05, 1e-9);
    EXPECT_NEAR(szereg.pobierz_elementy()[0]->pobierz_napiecie(), 5.0, 1e-9);
    EXPECT_NEAR(szereg.pobierz_elementy()[1]->pobierz_napiecie(), 15.0, 1e-9);
}

TEST(testy_polaczen, rownolegle_wyznacza_rezystancje_i_dzieli_prad) {
    polaczenie_rownolegle rownolegle("P1");
    rownolegle.dodaj_element(std::make_unique<rezystor>("R1", 100.0));
    rownolegle.dodaj_element(std::make_unique<rezystor>("R2", 100.0));

    EXPECT_NEAR(rownolegle.oblicz_rezystancje(), 50.0, 1e-9);
    rownolegle.oblicz_parametry(10.0);

    EXPECT_NEAR(rownolegle.pobierz_prad(), 0.2, 1e-9);
    EXPECT_NEAR(rownolegle.pobierz_elementy()[0]->pobierz_prad(), 0.1, 1e-9);
    EXPECT_NEAR(rownolegle.pobierz_elementy()[1]->pobierz_prad(), 0.1, 1e-9);
}

TEST(testy_polaczen, puste_polaczenie_lub_nullptr_rzuca_wyjatek) {
    polaczenie_szeregowe puste_szereg("puste_s");
    EXPECT_THROW(puste_szereg.oblicz_rezystancje(), blad_walidacji);
    EXPECT_THROW(puste_szereg.dodaj_element(nullptr), blad_walidacji);

    polaczenie_rownolegle puste_rown("puste_r");
    EXPECT_THROW(puste_rown.oblicz_rezystancje(), blad_walidacji);
}

// --- Testy klasy obwod_dc ---

TEST(testy_obwodu_dc, rozwiazuje_obwod_mieszany_z_rezystancja_wewnetrzna) {
    auto galaz = std::make_unique<polaczenie_rownolegle>("G1");
    galaz->dodaj_element(std::make_unique<rezystor>("R2", 200.0));
    galaz->dodaj_element(std::make_unique<rezystor>("R3", 200.0));

    auto glowna = std::make_unique<polaczenie_szeregowe>("glowna");
    glowna->dodaj_element(std::make_unique<rezystor>("R1", 90.0));
    glowna->dodaj_element(std::move(galaz));

    obwod_dc obwod(zrodlo_napiecia("V1", 20.0, 10.0), std::move(glowna));
    EXPECT_FALSE(obwod.czy_rozwiazany());
    EXPECT_THROW(obwod.pobierz_prad_calkowity(), blad_obwodu);

    obwod.rozwiaz();
    EXPECT_TRUE(obwod.czy_rozwiazany());
    EXPECT_NEAR(obwod.oblicz_rezystancje_obciazenia(), 190.0, 1e-9);
    EXPECT_NEAR(obwod.oblicz_rezystancje_calkowita(), 200.0, 1e-9);
    EXPECT_NEAR(obwod.pobierz_prad_calkowity(), 0.1, 1e-9);
    EXPECT_NEAR(obwod.pobierz_napiecie_zaciskowe(), 19.0, 1e-9);
    EXPECT_NEAR(obwod.pobierz_moc_calkowita(), 2.0, 1e-9);
}

TEST(testy_obwodu_dc, odrzuca_puste_obciazenie) {
    EXPECT_THROW(obwod_dc(zrodlo_napiecia("V1", 5.0), nullptr), blad_walidacji);
}

// --- Testy klasy parser_obwodu ---

TEST(testy_parsera, wczytuje_poprawny_obwod_zagniezdzony) {
    std::istringstream wejscie(R"(
        # Komentarz testowy
        ZRODLO V1 12.0
        SZEREGOWO glowna {
            REZYSTOR R1 100.0
            ROWNOLEGLO galaz_1 {
                REZYSTOR R2 200.0
                REZYSTOR R3 200.0
            }
        }
    )");

    obwod_dc obwod = parser_obwodu::wczytaj_ze_strumienia(wejscie);
    obwod.rozwiaz();

    EXPECT_NEAR(obwod.oblicz_rezystancje_obciazenia(), 200.0, 1e-9);
    EXPECT_NEAR(obwod.pobierz_prad_calkowity(), 0.06, 1e-9);
}

TEST(testy_parsera, wczytuje_zrodlo_z_rezystancja_wewnetrzna) {
    std::istringstream wejscie("ZRODLO V1 10.0 2.0\nREZYSTOR R1 8.0\n");
    obwod_dc obwod = parser_obwodu::wczytaj_ze_strumienia(wejscie);
    obwod.rozwiaz();

    EXPECT_NEAR(obwod.pobierz_prad_calkowity(), 1.0, 1e-9);
    EXPECT_NEAR(obwod.pobierz_napiecie_zaciskowe(), 8.0, 1e-9);
}

TEST(testy_parsera, zglasza_bledy_skladni_i_pliku) {
    std::istringstream pusty("");
    EXPECT_THROW(parser_obwodu::wczytaj_ze_strumienia(pusty), blad_skladni);

    std::istringstream bez_klamry("ZRODLO V1 12.0\nSZEREGOWO s1 { REZYSTOR R1 10.0");
    EXPECT_THROW(parser_obwodu::wczytaj_ze_strumienia(bez_klamry), blad_skladni);

    std::istringstream zla_liczba("ZRODLO V1 12abc\nREZYSTOR R1 10.0");
    EXPECT_THROW(parser_obwodu::wczytaj_ze_strumienia(zla_liczba), blad_skladni);

    std::istringstream pusta_grupa("ZRODLO V1 12.0\nSZEREGOWO s1 { }");
    EXPECT_THROW(parser_obwodu::wczytaj_ze_strumienia(pusta_grupa), blad_walidacji);

    EXPECT_THROW(parser_obwodu::wczytaj_z_pliku("nieistniejacy_plik_12345.txt"), blad_pliku);
}