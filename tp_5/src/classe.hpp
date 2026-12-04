#ifndef CLASSE_HPP
#define CLASSE_HPP

class Classe {
private:
    double borneInf;
    double borneSup;
    unsigned int quantite;

public:
    Classe(double inf, double sup) : borneInf(inf), borneSup(sup), quantite(0) {}

    void ajouter() {
        ++quantite;
    }

    double getBorneInf() const {
        return borneInf;
    }

    double getBorneSup() const {
        return borneSup;
    }

    unsigned int getQuantite() const {
        return quantite;
    }

    void setBorneInf(double bI){
        borneInf = bI;
    }
    
    void setBorneSup(double bS){
        borneSup = bS;
    }

    void setQuantite(int q){
        quantite = q;
    }

    bool operator<(const Classe& autre) const {
    return borneInf < autre.borneInf;
    }

    bool operator>(const Classe& autre) const {
    return borneInf > autre.borneInf;
    }
};

#endif