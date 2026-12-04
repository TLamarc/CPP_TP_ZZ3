#ifndef VALEUR_HPP
#define VALEUR_HPP

class Valeur {
private:
    double nombre;

public:
    Valeur(double n = 0.0) : nombre(n) {}

    void setNombre(double n) {
        nombre = n;
    }

    double getNombre() const {
        return nombre;
    }
};


#endif