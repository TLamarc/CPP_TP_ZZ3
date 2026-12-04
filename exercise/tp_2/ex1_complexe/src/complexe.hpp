#ifndef COMPLEXE_HPP
#define COMPLEXE_HPP

#include <ostream>

class Algebrique;

class Complexe {
public:
  virtual ~Complexe() {}

  virtual void afficher(std::ostream & flux) const = 0;

  virtual Algebrique versAlgebrique() const = 0;
};

std::ostream &operator<<(std::ostream & flux, const Complexe & c);

#endif
