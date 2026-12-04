#include "algebrique.hpp"
#include "polaire.hpp"

#include <cmath>

Algebrique::Algebrique(double re, double im):
	re_(re),
	im_(im)
{
}

Algebrique::Algebrique(const Polaire & p):
	re_(p.getMod() * std::cos(p.getArg())),
	im_(p.getMod() * std::sin(p.getArg()))
{
}

void Algebrique::afficher(std::ostream & flux) const {
  flux << "(re=" << re_ << ";im=" << im_ << ")";
}

Algebrique Algebrique::versAlgebrique() const { return *this; }

Algebrique operator+(Algebrique const & lhs, Algebrique const & rhs) {
	return Algebrique{lhs.getRe()+rhs.getRe(), lhs.getIm()+rhs.getIm()};
}

Algebrique operator-(Algebrique const & lhs, Algebrique const & rhs) {
	return Algebrique{lhs.getRe()-rhs.getRe(), lhs.getIm()-rhs.getIm()};
}

Algebrique operator*(Algebrique const & lhs, Algebrique const & rhs) {
	return Algebrique{
		lhs.getRe()*rhs.getRe() - lhs.getIm()*rhs.getIm(),
		lhs.getRe()*rhs.getIm() + lhs.getIm()*rhs.getRe()
	};
}

Algebrique operator/(Algebrique const & lhs, double d) {
	return Algebrique{lhs.getRe()/d, lhs.getIm()/d};
}
