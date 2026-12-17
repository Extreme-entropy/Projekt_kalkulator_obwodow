#include "parser_obwodu.hpp"
#include "bledy_obwodu.hpp"
#include "polaczenia.hpp"
#include "rezystor.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <vector>

namespace {

struct token {
    std::string tekst;
    int numer_linii;
};

std::string na_wielkie_litery(std::string tekst) {
    std::transform(tekst.begin(), tekst.end(), tekst.begin(),
                   [](unsigned char znak) { return static_cast<char>(std::toupper(znak)); });
    return tekst;
}

bool czy_slowo_kluczowe_lub_nawias(const std::string& tekst) {
    const std::string wielkie = na_wielkie_litery(tekst);
    return wielkie == "ZRODLO" || wielkie == "REZYSTOR" ||
           wielkie == "SZEREGOWO" || wielkie == "ROWNOLEGLO" ||
           tekst == "{" || tekst == "}";
}

// Zamienia strumien wejsciowy na liste tokenow z zachowaniem numerow linii i usunieciem komentarzy '#'.
std::vector<token> tokenizuj(std::istream& strumien) {
    std::vector<token> wynik;
    std::string linia;
    int numer_linii = 0;

    while (std::getline(strumien, linia)) {
        ++numer_linii;
        const auto pozycja_komentarza = linia.find('#');
        if (pozycja_komentarza != std::string::npos) {
            linia = linia.substr(0, pozycja_komentarza);
        }

        std::string biezacy;
        auto zamknij_token = [&]() {
            if (!biezacy.empty()) {
                wynik.push_back({biezacy, numer_linii});
                biezacy.clear();
            }
        };

        for (char znak : linia) {
            if (std::isspace(static_cast<unsigned char>(znak))) {
                zamknij_token();
            } else if (znak == '{' || znak == '}') {
                zamknij_token();
                wynik.push_back({std::string(1, znak), numer_linii});
            } else {
                biezacy.push_back(znak);
            }
        }
        zamknij_token();
    }
    return wynik;
}

// Wewnetrzny parser rekurencyjny przetwarzajacy ztokenizowany opis obwodu.
class analizator_tokenow {
public:
    explicit analizator_tokenow(std::vector<token> tokeny)
        : tokeny_(std::move(tokeny)) {}

    obwod_dc parsuj_obwod() {
        if (czy_koniec()) {
            throw blad_skladni(1, "Plik obwodu jest pusty.");
        }

        zrodlo_napiecia zrodlo = parsuj_zrodlo();
        auto obciazenie = parsuj_element();

        if (!czy_koniec()) {
            throw blad_skladni(biezacy().numer_linii,
                               "Nieoczekiwany token po definicji obwodu: '" + biezacy().tekst + "'.");
        }

        return obwod_dc(std::move(zrodlo), std::move(obciazenie));
    }

private:
    bool czy_koniec() const { return pozycja_ >= tokeny_.size(); }

    const token& biezacy() const { return tokeny_[pozycja_]; }

    const token& pobierz(const std::string& oczekiwany_opis) {
        if (czy_koniec()) {
            const int linia = tokeny_.empty() ? 1 : tokeny_.back().numer_linii;
            throw blad_skladni(linia, "Nieoczekiwany koniec pliku, oczekiwano: " + oczekiwany_opis + ".");
        }
        return tokeny_[pozycja_++];
    }

    double parsuj_liczbe(const token& tok, const std::string& opis) {
        try {
            std::size_t przetworzone = 0;
            const double wartosc = std::stod(tok.tekst, &przetworzone);
            if (przetworzone != tok.tekst.size()) {
                throw blad_skladni(tok.numer_linii, "Niepoprawna liczba dla " + opis + ": '" + tok.tekst + "'.");
            }
            return wartosc;
        } catch (const blad_skladni&) {
            throw;
        } catch (const std::exception&) {
            throw blad_skladni(tok.numer_linii, "Niepoprawna liczba dla " + opis + ": '" + tok.tekst + "'.");
        }
    }

    zrodlo_napiecia parsuj_zrodlo() {
        const token& slowo = pobierz("slowa kluczowego ZRODLO");
        if (na_wielkie_litery(slowo.tekst) != "ZRODLO") {
            throw blad_skladni(slowo.numer_linii, "Obwod musi zaczynac sie od definicji ZRODLO.");
        }

        const token& nazwa = pobierz("nazwy zrodla");
        const token& napiecie_tok = pobierz("wartosci napiecia zrodla");
        const double napiecie = parsuj_liczbe(napiecie_tok, "napiecia zrodla");

        double rezystancja_wew = 0.0;
        if (!czy_koniec() && !czy_slowo_kluczowe_lub_nawias(biezacy().tekst)) {
            const token& r_wew_tok = pobierz("rezystancji wewnetrznej");
            rezystancja_wew = parsuj_liczbe(r_wew_tok, "rezystancji wewnetrznej");
        }

        return zrodlo_napiecia(nazwa.tekst, napiecie, rezystancja_wew);
    }

    std::unique_ptr<element_obwodu> parsuj_element() {
        const token& slowo = pobierz("elementu (REZYSTOR, SZEREGOWO lub ROWNOLEGLO)");
        const std::string typ = na_wielkie_litery(slowo.tekst);

        if (typ == "REZYSTOR") {
            const token& nazwa = pobierz("nazwy rezystora");
            const token& r_tok = pobierz("wartosci rezystancji");
            const double wartosc_r = parsuj_liczbe(r_tok, "rezystancji");
            return std::make_unique<rezystor>(nazwa.tekst, wartosc_r);
        }

        if (typ == "SZEREGOWO" || typ == "ROWNOLEGLO") {
            const token& nazwa = pobierz("nazwy polaczenia");
            const token& otwarcie = pobierz("znaku '{'");
            if (otwarcie.tekst != "{") {
                throw blad_skladni(otwarcie.numer_linii, "Oczekiwano '{' po nazwie polaczenia '" + nazwa.tekst + "'.");
            }

            std::unique_ptr<polaczenie_zlozone> grupa;
            if (typ == "SZEREGOWO") {
                grupa = std::make_unique<polaczenie_szeregowe>(nazwa.tekst);
            } else {
                grupa = std::make_unique<polaczenie_rownolegle>(nazwa.tekst);
            }

            while (!czy_koniec() && biezacy().tekst != "}") {
                grupa->dodaj_element(parsuj_element());
            }

            if (czy_koniec()) {
                throw blad_skladni(otwarcie.numer_linii, "Brak zamykajacego '}' dla polaczenia '" + nazwa.tekst + "'.");
            }
            ++pozycja_;

            if (grupa->liczba_elementow() == 0) {
                throw blad_walidacji("Polaczenie '" + nazwa.tekst + "' w pliku jest puste.");
            }
            return grupa;
        }

        throw blad_skladni(slowo.numer_linii, "Nieznany typ elementu: '" + slowo.tekst + "'.");
    }

    std::vector<token> tokeny_;
    std::size_t pozycja_ = 0;
};

} // namespace

obwod_dc parser_obwodu::wczytaj_z_pliku(const std::string& sciezka) {
    std::ifstream plik(sciezka);
    if (!plik.is_open()) {
        throw blad_pliku("Nie mozna otworzyc pliku '" + sciezka + "'.");
    }
    return wczytaj_ze_strumienia(plik);
}

obwod_dc parser_obwodu::wczytaj_ze_strumienia(std::istream& strumien) {
    auto tokeny = tokenizuj(strumien);
    analizator_tokenow analizator(std::move(tokeny));
    return analizator.parsuj_obwod();
}