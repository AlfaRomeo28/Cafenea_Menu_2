#ifndef ALERTALOG_HPP
#define ALERTALOG_HPP

#include "ObservatorStoc.hpp"

// scrie in log cand un ingredient se imputineaza sau este reaprovizionat
class AlertaLog : public ObservatorStoc
{
public:
    void laStocScazut(const Ingrediente& ingredient) override;
    void laStocRefacut(const Ingrediente& ingredient) override;
};

#endif
