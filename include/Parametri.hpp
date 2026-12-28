#ifndef PARAMETRI_HPP
#define PARAMETRI_HPP

#include <map>
#include <sstream>
#include <string>
#include "Exceptii.hpp"

// parametrii de creare ai unui obiect: nume camp -> valoare scrisa ca text
// (vin din JSON sau de la tastatura)
using Parametri = std::map<std::string, std::string>;

// extrage un camp si il converteste la tipul cerut (int, double, bool...);
// arunca EroareDateInvalide daca lipseste sau nu poate fi convertit
template <typename T>
T parametru(const Parametri& parametri, const std::string& camp)
{
    auto it = parametri.find(camp);
    if (it == parametri.end())
        throw EroareDateInvalide("lipseste campul '" + camp + "'.");

    std::istringstream in(it->second);
    T valoare{};
    std::string ramas;
    if (!(in >> std::boolalpha >> valoare) || (in >> ramas))
        throw EroareDateInvalide("campul '" + camp + "' are o valoare invalida: '" + it->second + "'.");
    return valoare;
}

// textul se ia intreg, cu spatii (de exemplu "Happy Hour Espresso")
template <>
inline std::string parametru<std::string>(const Parametri& parametri, const std::string& camp)
{
    auto it = parametri.find(camp);
    if (it == parametri.end())
        throw EroareDateInvalide("lipseste campul '" + camp + "'.");
    return it->second;
}

#endif
