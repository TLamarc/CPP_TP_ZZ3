#include "algebrique.hpp"
#include "polaire.hpp"
#include <cmath>

Algebrique::Algebrique() : re(0), im(0){}

Algebrique::Algebrique(double r, double i) : re(r), im(i){}

Algebrique::Algebrique(const Polaire& p){
    re = p.getMod() * std::cos(p.getArg());
    im = p.getMod() * std::sin(p.getArg());
}


double Algebrique::getRe() const {
    return re;
}

double Algebrique::getIm() const {
    return im;
}

void Algebrique::setRe(double r){
    re = r;
}

void Algebrique::setIm(double i){
    im = i;
}

void Algebrique::afficher(std::ostream& flux) const {
    flux << "(re=" << re << ";" << "im=" << im << ")" ;
}

Algebrique Algebrique::versAlgebrique() const {
    return *this;
}

Algebrique Algebrique::operator+(const Algebrique& a) const{
    return Algebrique(re + a.getRe(), im + a.getIm());
}

Algebrique Algebrique::operator-(const Algebrique& a) const{
    return Algebrique(re - a.getRe(), im - a.getIm());
}

Algebrique Algebrique::operator*(const Algebrique& a) const{
    return Algebrique(re * a.getRe() - im * a.getIm(), re * a.getIm() + im * a.getRe());
}

Algebrique Algebrique::operator/(double d) const{
    return Algebrique(re/d, im/d);
}