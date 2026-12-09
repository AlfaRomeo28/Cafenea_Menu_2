#ifndef LIVRATORDISTANTA_HPP
#define LIVRATORDISTANTA_HPP

#include "Livrator.hpp"

// taxa depinde de distanta: taxa de baza plus un pret pe kilometru
class LivratorDistanta : public Livrator
{
private:
    double taxaBaza;
    double pretPeKm;
    double distantaKm;

protected:
    double taxaImpl(double valoareComanda) const override;
    void afiseazaImpl(std::ostream& os) const override;

public:
    LivratorDistanta(const std::string& numeFirma, double taxaDeBaza, double pretKm, double distanta);
    std::unique_ptr<Livrator> clone() const override;
};

#endif
