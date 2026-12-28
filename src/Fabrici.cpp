#include "Fabrici.hpp"
#include "../include/LivratorFix.hpp"
#include "../include/LivratorPrag.hpp"
#include "../include/LivratorProcent.hpp"
#include "../include/PromotieNPlusUnu.hpp"
#include "../include/PromotiePragCantitate.hpp"
#include "../include/PromotieProcent.hpp"
#include "../include/PromotieReducereFixa.hpp"

namespace
{
    // campul "activa" este optional (lipsa = promotie oprita)
    bool esteActiva(const Parametri& p)
    {
        return p.find("activa") != p.end() && parametru<bool>(p, "activa");
    }
}

Fabrica<Promotie> creeazaFabricaPromotii()
{
    Fabrica<Promotie> fabrica("promotii");

    fabrica.inregistreaza("procent", {"nume", "produs", "procent"}, [](const Parametri& p) {
        return std::make_unique<PromotieProcent>(parametru<std::string>(p, "nume"),
                                                 parametru<std::string>(p, "produs"),
                                                 parametru<double>(p, "procent"), esteActiva(p));
    });
    fabrica.inregistreaza("n_plus_unu", {"nume", "produs", "n"}, [](const Parametri& p) {
        return std::make_unique<PromotieNPlusUnu>(parametru<std::string>(p, "nume"),
                                                  parametru<std::string>(p, "produs"),
                                                  parametru<int>(p, "n"), esteActiva(p));
    });
    fabrica.inregistreaza("prag", {"nume", "produs", "prag", "procent"}, [](const Parametri& p) {
        return std::make_unique<PromotiePragCantitate>(parametru<std::string>(p, "nume"),
                                                       parametru<std::string>(p, "produs"),
                                                       parametru<int>(p, "prag"),
                                                       parametru<double>(p, "procent"), esteActiva(p));
    });
    fabrica.inregistreaza("fixa", {"nume", "produs", "suma"}, [](const Parametri& p) {
        return std::make_unique<PromotieReducereFixa>(parametru<std::string>(p, "nume"),
                                                      parametru<std::string>(p, "produs"),
                                                      parametru<double>(p, "suma"), esteActiva(p));
    });
    return fabrica;
}

Fabrica<Livrator> creeazaFabricaLivratori()
{
    Fabrica<Livrator> fabrica("livratori");

    fabrica.inregistreaza("procent", {"firma", "procent"}, [](const Parametri& p) {
        return std::make_unique<LivratorProcent>(parametru<std::string>(p, "firma"),
                                                 parametru<double>(p, "procent"));
    });
    fabrica.inregistreaza("fix", {"firma", "taxa"}, [](const Parametri& p) {
        return std::make_unique<LivratorFix>(parametru<std::string>(p, "firma"),
                                             parametru<double>(p, "taxa"));
    });
    fabrica.inregistreaza("prag", {"firma", "prag", "taxa"}, [](const Parametri& p) {
        return std::make_unique<LivratorPrag>(parametru<std::string>(p, "firma"),
                                              parametru<double>(p, "prag"),
                                              parametru<double>(p, "taxa"));
    });
    return fabrica;
}
