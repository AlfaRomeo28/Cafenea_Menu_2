#ifndef CAFENEA_HPP
#define CAFENEA_HPP

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "Client.hpp"
#include "Comanda.hpp"
#include "CReteta.hpp"
#include "IstoricVanzari.hpp"
#include "Ingrediente.hpp"
#include "Livrare.hpp"
#include "Promotie.hpp"
#include "RaportFinanciar.hpp"
#include "Reteta.hpp"
#include "ObservatorStoc.hpp"

class Cafenea
{
private:
    std::string nume;
    double balansf;
    std::vector<Ingrediente> stocIngrediente;
    std::vector<Reteta> catalogR;
    IstoricVanzari istoric;
    int urmatorulIdComanda;
    std::vector<std::unique_ptr<Promotie> > promotii;// pointeri la baza: apeluri virtuale
    std::vector<std::shared_ptr<ObservatorStoc> > observatori;
    std::vector<Livrare> livrari;                       // livrarile inregistrate de barista
    double cheltuieliReaprovizionare;
    double cheltuieliLivrare;     // taxele platite firmelor de livrare
    void anuntaStocScazut(const Ingrediente& ingredient) const;
    void anuntaStocRefacut(const Ingrediente& ingredient) const;

    int gasesteIndexIngredient(const std::string& denumire) const;
    int gasesteIndexReteta(const std::string& denumire) const;
    int gasesteIndexPromotieNume(const std::string& numePromotie) const;
    // promotia activa cu cel mai mic total pentru cantitatea data, sau -1
    int gasesteIndexPromotie(const std::string& produs, double pretUnitar, int cantitate) const;
    bool stocAcopera(const std::vector<CReteta>& necesar) const;
    double costMateriePrimaVanduta() const;
public:
    Cafenea(const std::string& numeCafenea, double fondInitial);
    Cafenea(const Cafenea& alta);                 // copiaza promotiile prin clone()
    Cafenea(Cafenea&& alta) noexcept = default;
    Cafenea& operator=(Cafenea alta);             // copy and swap
    ~Cafenea() = default;

    void adaugaIngredient(const Ingrediente& ing);
    void adaugaReteta(const Reteta& ret);
    void adaugaPromotie(std::unique_ptr<Promotie> promo);
    bool seteazaStarePromotie(const std::string& numePromotie, bool activa);

    // arunca EroareFisier daca fisierul lipseste sau nu contine niciun ingredient valid
    int incarcaIngredienteDinFisier(const std::string& cale);

    std::vector<std::string> numeBauturi() const;
    bool poatePrepara(const std::string& numeBautura) const;
    void proceseazaComanda(const std::string& numeBautura);
    void plaseazaComanda(Client& client, const std::vector<std::string>& produse);
    void reaprovizioneaza(const std::string& denumireIngredient, double cantitate);
    void adaugaObservator(std::shared_ptr<ObservatorStoc> observator);

    // livrare: produsele pe care le ia livratorul; taxa firmei se scade din balanta
    void inregistreazaLivrare(const std::vector<std::string>& produse, const Livrator& livrator);
    void afiseazaLivrari() const;

    void afiseazaRaportProfitabilitate() const;
    void afiseazaIstoric() const;
    void afiseazaPromotii() const;
    void afiseazaRaportFinanciar() const;
    RaportFinanciar raportFinanciar() const;
    bool salveazaRaportVanzari(const std::string& cale) const;
    bool salveazaStocInFisier(const std::string& cale) const;

    friend void swap(Cafenea& a, Cafenea& b) noexcept;
    friend std::ostream& operator<<(std::ostream& os, const Cafenea& c);
};

#endif
