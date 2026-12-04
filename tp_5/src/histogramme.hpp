#ifndef HISTOGRAMME_HPP
#define HISTOGRAMME_HPP

#include <vector>
#include <algorithm>
#include <functional>
#include <map>
#include "classe.hpp"
#include "echantillon.hpp"

template<typename Compare = std::less<Classe>>
class Histogramme {
private:
    std::vector<Classe> classes;
    std::multimap<Classe, Valeur> valeursParClasse;

public:
    template<typename OtherCompare>
    Histogramme(const Histogramme<OtherCompare>& autre) {
        for(const Classe& c : autre.getClasses()){
            classes.push_back(c);
        }

        std::sort(classes.begin(), classes.end(), Compare{});
    }
    
    

    Histogramme(double borneInf, double borneSup, unsigned nbClasses) {
        double amplitude = (borneSup - borneInf) / nbClasses;

        for (unsigned i = 0; i < nbClasses; ++i) {
            double inf = borneInf + i * amplitude;
            double sup = borneInf + (i + 1) * amplitude;

            classes.emplace_back(inf, sup);
        }

        std::sort(classes.begin(), classes.end(), Compare{});
    }

    const std::vector<Classe>& getClasses() const {
        return classes;
    }

    void ajouter(const Echantillon& e) {
        for (size_t i = 0; i < e.getTaille(); ++i) {

            double valeur = e.getValeur(i).getNombre();

            for (Classe& c : classes) {
                if (valeur >= c.getBorneInf() &&
                    valeur < c.getBorneSup()) {

                    c.ajouter();
                    break;
                }
            }
        }
    }
    void ajouter(double valeur) {
        for (Classe& c : classes) {
            if (valeur >= c.getBorneInf() &&
                valeur < c.getBorneSup()) {

                c.ajouter();

                valeursParClasse.emplace(c, Valeur(valeur));

                break;
            }
        }

        std::sort(classes.begin(), classes.end(), Compare{});
    }

    const  std::multimap<Classe, Valeur>& getValeurs() const {
        return valeursParClasse;
    }
    auto getValeurs(const Classe& c) const {
        return valeursParClasse.equal_range(c);
    }
};

using Histo = Histogramme<>;

struct ComparateurQuantite {
    bool operator()(const Classe& a, const Classe& b) const {
        if (a.getQuantite() != b.getQuantite()) {
            return a.getQuantite() > b.getQuantite();
        }

        return a.getBorneInf() < b.getBorneInf();
    }
};

//struct


#endif