#include "ListaAprovizionare.hpp"

void ListaAprovizionare::laStocScazut(const Ingrediente& ingredient)
{
    denumiri.insert(ingredient.getdenumire());
}

void ListaAprovizionare::laStocRefacut(const Ingrediente& ingredient)
{
    denumiri.erase(ingredient.getdenumire());
}

std::ostream& operator<<(std::ostream& os, const ListaAprovizionare& lista)
{
    if (lista.denumiri.empty())
        return os << "Nu e nimic de reaprovizionat.";

    os << "De reaprovizionat:";
    for (const std::string& denumire : lista.denumiri)
        os << "\n  * " << denumire;
    return os;
}
