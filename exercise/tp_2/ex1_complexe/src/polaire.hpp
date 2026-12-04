#ifndef POLAIRE_HPP
#define POLAIRE_HPP

#include <cmath>
#include <numbers>
#include <ostream>

#include "complexe.hpp"

class Polaire : public Complexe {
  double mod_;
  double arg_;

public:
  Polaire(double mod = 0.0, double arg = 0.0);
  Polaire(const Algebrique & a);

  double getMod() const { return mod_; }
  double getArg() const { return arg_; }

  void setMod(double mod) { mod_ = mod; }
  void setArg(double arg) { arg_ = std::remainder(arg, 2*std::numbers::pi); }

  void afficher(std::ostream & flux) const override;
  Algebrique versAlgebrique() const override;
};

#endif
