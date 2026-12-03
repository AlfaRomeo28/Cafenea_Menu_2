#include "LivratorPrag.hpp"
#include "Exceptii.hpp"

LivratorPrag::LivratorPrag(const std::string& numeFirma, double pragGratuit, double taxa)
    : Livrator(numeFirma), prag(pragGratuit), taxaSubPrag(taxa)
{
    if (prag <= 0.0)
        throw EroareDateInvalide("Pragul pentru livrare gratuita trebuie sa fie pozitiv.");
    if (taxaSubPrag < 0.0)
        throw EroareDateInvalide("Taxa de livrare nu poate fi negativa.");
}

double LivratorPrag::taxaImpl(double valoareComanda) const
{
    return valoareComanda >= prag ? 0.0 : taxaSubPrag;
}

void LivratorPrag::afiseazaImpl(std::ostream& os) const
{
    os << "gratuit de la " << prag << " Lei leuti, altfel " << taxaSubPrag << " Lei leuti";
}

std::unique_ptr<Livrator> LivratorPrag::clone() const
{
    return std::make_unique<LivratorPrag>(*this);
}