#pragma once

#include <stdexcept>
#include <string>

// Hierarchia wyjatkow domenowych sygnalizujacych bledy w modelu obwodu oraz podczas wczytywania pliku.
class blad_obwodu : public std::runtime_error {
public:
    explicit blad_obwodu(const std::string& komunikat)
        : std::runtime_error(komunikat) {}
};

class blad_walidacji : public blad_obwodu {
public:
    explicit blad_walidacji(const std::string& komunikat)
        : blad_obwodu("Blad walidacji: " + komunikat) {}
};

class blad_pliku : public blad_obwodu {
public:
    explicit blad_pliku(const std::string& komunikat)
        : blad_obwodu("Blad pliku: " + komunikat) {}
};

class blad_skladni : public blad_obwodu {
public:
    blad_skladni(int numer_linii, const std::string& komunikat)
        : blad_obwodu("Blad skladni (linia " + std::to_string(numer_linii) + "): " + komunikat),
          numer_linii_(numer_linii) {}

    int pobierz_numer_linii() const { return numer_linii_; }

private:
    int numer_linii_;
};