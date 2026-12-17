#pragma once

#include "obwod_dc.hpp"
#include <istream>
#include <string>

// Parser wczytujacy definicje obwodu DC z pliku tekstowego lub dowolnego strumienia wejsciowego.
class parser_obwodu {
public:
    static obwod_dc wczytaj_z_pliku(const std::string& sciezka);
    static obwod_dc wczytaj_ze_strumienia(std::istream& strumien);
};