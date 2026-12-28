#ifndef LISTAAPROVIZIONARE_HPP
#define LISTAAPROVIZIONARE_HPP

#include <iostream>
#include <set>
#include <string>
#include "ObservatorStoc.hpp"

// tine minte ingredientele care trebuie comandate: intra in lista cand scad, ies cand sunt refacute
class ListaAprovizionare : public ObservatorStoc
{
private:
    std::set<std::string> denumiri;

public:
    void laStocScazut(const Ingrediente& ingredient) override;
    void laStocRefacut(const Ingrediente& ingredient) override;

    friend std::ostream& operator<<(std::ostream& os, const ListaAprovizionare& lista);
};

#endif
