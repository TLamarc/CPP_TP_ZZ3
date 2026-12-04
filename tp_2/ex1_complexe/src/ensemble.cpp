#include "ensemble.hpp"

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