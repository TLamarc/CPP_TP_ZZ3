#ifndef carte_hpp
#define carte_hpp

class UsineCarte;
class Carte{
private:
    int value;
    Carte() = defaut;
    Carte(int v);
public:
    int getValeur() const;
    friend UsineCarte;
}

class UsineCarte{
private:
    int compteur = 0;
public:
    std::unique_ptr<Carte> getCarte() const;
}

#endif