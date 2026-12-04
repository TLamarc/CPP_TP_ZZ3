#ifndef ECHANTILLON_HPP
#define ECHANTILLON_HPP

#include <vector>
#include <algorithm>
#include <stdexcept>
#include "valeur.hpp"

class Echantillon {
private:
    std::vector<Valeur> valeurs;

public:
    void ajouter(const Valeur& v) {
        valeurs.push_back(v);
    }

   const Valeur& getValeur(size_t indice) const {
        return valeurs.at(indice);
    }

    size_t getTaille() const {
        return valeurs.size();
    }

    const Valeur& getMinimum() const {
        if(valeurs.empty()){
          throw(std::domain_error("VIDE"));
        }
        auto it = std::min_element(
            valeurs.begin(),
            valeurs.end(),
            [](const Valeur& a, const Valeur& b) {
                return a.getNombre() < b.getNombre();
            }
        );

        return *it;
    }

    const Valeur& getMaximum() const {
        if(valeurs.empty()){
            throw(std::domain_error("VIDE"));
        }
        auto it = std::max_element(
            valeurs.begin(),
            valeurs.end(),
            [](const Valeur& a, const Valeur& b){
                return a.getNombre() < b.getNombre();
            }
        );

        return *it;
    }

};

#endif