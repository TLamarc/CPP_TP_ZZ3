#include "polaire.hpp"
#include "algebrique.hpp"

#include <cmath>

Polaire::Polaire(double mod, double arg):
	mod_(mod),
	arg_(arg)
{
}

Polaire::Polaire(const Algebrique & a):
  mod_(std::sqrt(a.getRe() * a.getRe() + a.getIm() * a.getIm())),
	arg_(std::atan2(a.getIm(), a.getRe()))
{
}

void Polaire::afficher(std::ostream & flux) const {
  flux << "(mod=" << mod_ << ";arg=" << arg_ << ")";
}

Algebrique Polaire::versAlgebrique() const { return Algebrique(*this); }
