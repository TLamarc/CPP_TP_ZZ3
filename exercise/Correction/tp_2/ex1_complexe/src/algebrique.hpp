#ifndef ALGEBRIQUE_HPP
#define ALGEBRIQUE_HPP

#include <ostream>

#include "complexe.hpp"

class Polaire;

class Algebrique : public Complexe {
private:
  double re_;
  double im_;

public:
  Algebrique(double re = 0.0, double im = 0.0);
  Algebrique(const Polaire & p);

  double getRe() const { return re_; }
  double getIm() const { return im_; }

  void setRe(double re) { re_ = re; }
  void setIm(double im) { im_ = im; }

  void afficher(std::ostream & flux) const override;

  Algebrique versAlgebrique() const override;
};

Algebrique operator+(Algebrique const &, Algebrique const &);
Algebrique operator-(Algebrique const &, Algebrique const &);
Algebrique operator*(Algebrique const &, Algebrique const &);
Algebrique operator/(Algebrique const &, double);

#endif
