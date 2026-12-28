#ifndef OBSERVATORSTOC_HPP
#define OBSERVATORSTOC_HPP

#include "Ingrediente.hpp"

// Sablonul Observer: Cafenea anunta observatorii cand un ingredient scade sub prag
// si cand este adus din nou peste prag. Fiecare observator reactioneaza in felul lui.
class ObservatorStoc
{
protected:
    ObservatorStoc() = default;
    ObservatorStoc(const ObservatorStoc&) = delete;
    ObservatorStoc& operator=(const ObservatorStoc&) = delete;

public:
    virtual ~ObservatorStoc() = default;

    virtual void laStocScazut(const Ingrediente& ingredient) = 0;
    virtual void laStocRefacut(const Ingrediente& ingredient) = 0;
};

#endif
