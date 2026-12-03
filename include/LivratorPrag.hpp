#ifndef LIVRATORPRAG_HPP
#define LIVRATORPRAG_HPP

#include "Livrator.hpp"

// livrare gratuita de la o anumita valoare a comenzii; sub prag, taxa fixa
class LivratorPrag : public Livrator
{
private:
    double prag;
    double taxaSubPrag;

protected:
    double taxaImpl(double valoareComanda) const override;
    void afiseazaImpl(std::ostream& os) const override;

public:
    LivratorPrag(const std::string& numeFirma, double pragGratuit, double taxa);
    std::unique_ptr<Livrator> clone() const override;
};

#endif
