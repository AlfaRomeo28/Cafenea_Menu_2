#include "LivratorDistanta.hpp"
#include "Exceptii.hpp"

LivratorDistanta::LivratorDistanta(const std::string& numeFirma, double taxaDeBaza, double pretKm,
                                   double distanta)
    : Livrator(numeFirma), taxaBaza(taxaDeBaza), pretPeKm(pretKm), distantaKm(distanta)
{
    if (taxaBaza < 0.0 || pretPeKm < 0.0)
        throw EroareDateInvalide("Taxa de baza si pretul pe km nu pot fi negative.");
    if (distantaKm <= 0.0)
        throw EroareDateInvalide("Distanta de livrare trebuie sa fie pozitiva.");
}

double LivratorDistanta::taxaImpl(double) const
{
    return taxaBaza + pretPeKm * distantaKm;
}

void LivratorDistanta::afiseazaImpl(std::ostream& os) const
{
    os << taxaBaza << " Lei leuti + " << pretPeKm << " Lei leuti/km x " << distantaKm << " km";
}

std::unique_ptr<Livrator> LivratorDistanta::clone() const
{
    return std::make_unique<LivratorDistanta>(*this);
}
