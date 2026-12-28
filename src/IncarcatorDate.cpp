#include "../include/IncarcatorDate.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include "../include/Exceptii.hpp"
#include "Fabrici.hpp"

using json = nlohmann::json;

namespace
{
    json citesteLista(const std::string& cale)
    {
        std::ifstream fisier(cale);
        if (!fisier.is_open())
            throw EroareFisier(cale, "nu pot deschide fisierul");

        json continut;
        try
        {
            continut = json::parse(fisier);
        }
        catch (const json::exception& e)
        {
            throw EroareFisier(cale, std::string("JSON invalid: ") + e.what());
        }
        if (!continut.is_array())
            throw EroareFisier(cale, "se astepta o lista de obiecte JSON");
        return continut;
    }

    Reteta creeazaReteta(const json& j)
    {
        std::vector<CReteta> componente;
        for (const json& c : j.at("ingrediente"))
            componente.emplace_back(c.at("nume").get<std::string>(), c.at("cantitate").get<double>());
        return Reteta(j.at("denumire").get<std::string>(), j.at("pret").get<double>(), componente);
    }

    // campurile unui obiect JSON, ca text, in forma ceruta de fabrici
    Parametri citesteParametri(const json& j)
    {
        Parametri parametri;
        for (const auto& element : j.items())
            parametri[element.key()] = element.value().is_string() ? element.value().get<std::string>()
                                                                    : element.value().dump();
        return parametri;
    }
}

std::vector<Reteta> IncarcatorDate::incarcaRetete(const std::string& cale)
{
    std::vector<Reteta> retete;
    try
    {
        for (const json& j : citesteLista(cale))
            retete.push_back(creeazaReteta(j));
    }
    catch (const json::exception& e)
    {
        throw EroareFisier(cale, std::string("camp lipsa sau de tip gresit: ") + e.what());
    }
    return retete;
}

// tipul fiecarei promotii (campul "tip") se transforma in obiect de catre fabrica
std::vector<std::unique_ptr<Promotie> > IncarcatorDate::incarcaPromotii(const std::string& cale)
{
    const Fabrica<Promotie> fabrica = creeazaFabricaPromotii();
    std::vector<std::unique_ptr<Promotie> > promotii;
    try
    {
        for (const json& j : citesteLista(cale))
        {
            Parametri parametri = citesteParametri(j);
            promotii.push_back(fabrica.creeaza(parametru<std::string>(parametri, "tip"), parametri));
        }
    }
    catch (const json::exception& e)
    {
        throw EroareFisier(cale, std::string("camp lipsa sau de tip gresit: ") + e.what());
    }
    return promotii;
}
