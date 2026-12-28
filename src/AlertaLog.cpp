#include "AlertaLog.hpp"
#include <spdlog/spdlog.h>

void AlertaLog::laStocScazut(const Ingrediente& ingredient)
{
    spdlog::warn("[STOC SCAZUT] {}: au ramas {} {}", ingredient.getdenumire(),
                 ingredient.getcantitateDisponibila(), ingredient.getunitateMasura());
}

void AlertaLog::laStocRefacut(const Ingrediente& ingredient)
{
    spdlog::info("[STOC REFACUT] {}: {} {}", ingredient.getdenumire(),
                 ingredient.getcantitateDisponibila(), ingredient.getunitateMasura());
}
