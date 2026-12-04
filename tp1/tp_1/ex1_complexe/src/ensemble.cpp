#include "ensemble.hpp"

void Ensemble::ajouter(Complexe& z){
    elements.push_back(&z);
}

std::size_t Ensemble::size() const{
    return elements.size();
}

Ensemble::iterator Ensemble::begin() {
    return elements.begin();
}

Ensemble::iterator Ensemble::end() {
    return elements.end();
}

Ensemble::const_iterator Ensemble::begin() const {
    return elements.begin();
}

Ensemble::const_iterator Ensemble::end() const {
    return elements.end();
}
Algebrique moyenne(const Ensemble& ens) {
    if (ens.size() == 0) {
        return Algebrique(0.0, 0.0);
    }

    double sommeRe = 0.0;
    double sommeIm = 0.0;

    for (Ensemble::const_iterator it = ens.begin();
         it != ens.end(); ++it) {
        Algebrique z = (*it)->versAlgebrique();

        sommeRe += z.getRe();
        sommeIm += z.getIm();
    }

    return Algebrique(
        sommeRe / ens.size(),
        sommeIm / ens.size()
    );
}

Algebrique MoyenneAlgebrique::operator()(const Ensemble& ens) const {
    return moyenne(ens);
}

Polaire MoyennePolaire::operator()(const Ensemble& ens) const {
    return Polaire(moyenne(ens));
}