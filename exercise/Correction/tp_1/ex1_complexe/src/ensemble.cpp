#include "ensemble.hpp"
#include "complexe.hpp"

void Ensemble::ajouter(Complexe & c) { elements_.push_back(&c); }

Algebrique moyenne(const Ensemble & ens) {
  double sre = 0.0;
  double sim = 0.0;
  std::size_t n = 0;

  for (Ensemble::const_iterator it = ens.begin(); it != ens.end(); ++it) {
    Algebrique a = (*it)->versAlgebrique();

    sre += a.getRe();
    sim += a.getIm();
    ++n;
  }

  if (n == 0) return Algebrique(0.0, 0.0);
  return Algebrique(sre / n, sim / n);
}

Algebrique MoyenneAlgebrique::operator()(const Ensemble & ens) const {
  return moyenne(ens);
}

Polaire MoyennePolaire::operator()(const Ensemble & ens) const {
  return Polaire(moyenne(ens));
}
