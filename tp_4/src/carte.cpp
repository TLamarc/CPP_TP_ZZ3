#include "carte.hpp"
static int UsineCarte::compteur = 0

Carte::Carte(int v) : value(v){}

int Carte::getCarte() const {
    return value;
}

std::unique_ptr<Carte> UsineCarte::getCarte() const{
    if(compteur >= 52){
        return nullptr;
    }
    
    
}