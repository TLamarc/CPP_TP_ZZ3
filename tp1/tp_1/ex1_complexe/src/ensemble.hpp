#ifndef ensemble_hpp
#define ensemble_hpp

#include <vector>
#include <cstddef>
#include "complexe.hpp"
#include "algebrique.hpp"
#include "polaire.hpp"

class Ensemble{
private:
    std::vector<Complexe*> elements;
public:
    using iterator = std::vector<Complexe*>::iterator;
    using const_iterator = std::vector<Complexe*>::const_iterator;

    void ajouter(Complexe& z);
    std::size_t size() const;

    iterator begin();
    iterator end();

    const_iterator begin() const;
    const_iterator end() const;
};
Algebrique moyenne(const Ensemble& ens);

class MoyenneAlgebrique {
public:
    Algebrique operator()(const Ensemble& ens) const;
};

class MoyennePolaire {
public:
    Polaire operator()(const Ensemble& ens) const;
};

#endif