#ifndef ensemble_hpp
#define ensemble_hpp

#include <vector>
#include <cstddef>
#include "complexe.hpp"
#include "algebrique.hpp"
#include "polaire.hpp"

template<typename T>
class Ensemble{
private:
    std::vector<T> elements;
public:
    using value_type = T;
    using iterator = std::vector<T>::iterator;
    using const_iterator = std::vector<T>::const_iterator;

    void ajouter(const T& z) {
        elements.push_back(z);
    }

    std::size_t size() const {
        return elements.size();
    }

    iterator begin() {
        return elements.begin();
    }

    iterator end() {
        return elements.end();
    }

    const_iterator begin() const {
        return elements.begin();
    }

    const_iterator end() const {
        return elements.end();
    }
};
template<typename T>
T moyenne(const Ensemble<T>& ens) {
    Algebrique sum(0.0, 0.0);

    if (ens.size() == 0) {
        return T(sum);
    }

    for (const T& z : ens) {
        sum = sum + z;
    }

    Algebrique res(
        sum.getRe() / ens.size(),
        sum.getIm() / ens.size()
    );

    return T(res);
};

template<typename Conteneur>
typename Conteneur::value_type
moyenne_generique(const Conteneur& nombres) {
    using T = typename Conteneur::value_type;

    Algebrique sum(0.0, 0.0);
    if (nombres.size() == 0) {
        return T(sum);
    }

        for (const T& z : nombres) {
        sum = sum+ z;
        //sum = sum + z.versAlgebrique();
    }

    Algebrique res(
        sum.getRe() / nombres.size(),
        sum.getIm() / nombres.size()
    );

    return T(res);


};
/* Algebrique moyenne(const Ensemble& ens);

class MoyenneAlgebrique {
public:
    Algebrique operator()(const Ensemble& ens) const;
};

class MoyennePolaire {
public:
    Polaire operator()(const Ensemble& ens) const;
};
*/
#endif