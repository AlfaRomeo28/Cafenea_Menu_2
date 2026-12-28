#ifndef FABRICA_HPP
#define FABRICA_HPP

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "Exceptii.hpp"
#include "Parametri.hpp"

// Sablonul Factory, scris generic: creeaza obiecte dintr-o ierarhie (Baza) dupa numele tipului.
// Fiecare tip se inregistreaza o singura data, cu lista campurilor de care are nevoie.
template <typename Baza>
class Fabrica
{
public:
    using Creator = std::function<std::unique_ptr<Baza>(const Parametri&)>;

private:
    struct Intrare
    {
        std::vector<std::string> campuri;
        Creator creator;
    };

    std::string denumire;                    // doar pentru mesajele de eroare
    std::map<std::string, Intrare> intrari;

    const Intrare& cauta(const std::string& tip) const
    {
        auto it = intrari.find(tip);
        if (it == intrari.end())
            throw EroareDateInvalide(denumire + ": tip necunoscut '" + tip + "'.");
        return it->second;
    }

public:
    explicit Fabrica(std::string numeFabrica) : denumire(std::move(numeFabrica)) {}

    void inregistreaza(const std::string& tip, std::vector<std::string> campuri, Creator creator)
    {
        if (!intrari.emplace(tip, Intrare{std::move(campuri), std::move(creator)}).second)
            throw EroareDateInvalide(denumire + ": tipul '" + tip + "' este deja inregistrat.");
    }

    std::vector<std::string> tipuri() const
    {
        std::vector<std::string> rezultat;
        for (const auto& intrare : intrari)
            rezultat.push_back(intrare.first);
        return rezultat;
    }

    const std::vector<std::string>& campuri(const std::string& tip) const
    {
        return cauta(tip).campuri;
    }

    std::unique_ptr<Baza> creeaza(const std::string& tip, const Parametri& parametri) const
    {
        return cauta(tip).creator(parametri);
    }
};

#endif
