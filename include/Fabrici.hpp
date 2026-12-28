#ifndef FABRICI_HPP
#define FABRICI_HPP

#include "Fabrica.hpp"
#include "Livrator.hpp"
#include "Promotie.hpp"

// cele doua fabrici ale proiectului: instantieri ale sablonului Fabrica
Fabrica<Promotie> creeazaFabricaPromotii();
Fabrica<Livrator> creeazaFabricaLivratori();

#endif
