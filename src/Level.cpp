#include "Level.hpp"
#include "Monde.hpp"
#include <stdexcept>


Level::Level(int courant, std::vector<Monde*> &m ) : idCourant{courant} {
    mondes.swap(m);
}

//copie profonde
Level::Level(const Level &autre): 
    idCourant{autre.idCourant}, chemin{autre.chemin} {
        for (size_t i = 0; i < autre.mondes.size(); i++){
            if(autre.mondes[i] != nullptr){
                mondes.push_back(new Monde(*autre.mondes[i]));
            } else {
                mondes.push_back(nullptr);
            }
            
        }
        
    }

Level &Level::operator=(const Level &autre)
{
    if (this != &autre) {
        idCourant = autre.idCourant;
        mondes = autre.mondes;
    }
    return *this;
}
/*
void Level::creerMonde(int c, int l){
    if( idCourant == -1){
        mondes.push_back(new Monde(idCourant,idCourant+1,c,l));
    }
    idCourant++;
}*/

Monde &Level::operator[](int id){
    if(id >= 0 && id < mondes.size())
        throw std::out_of_range("Id hors de l'Univers");
    return *mondes[id];
}

const Monde &Level::operator[](int id) const{
    if(id >= 0 && id < mondes.size())
        throw std::out_of_range("Id hors de l'Univers");
    return *mondes[id];
}

Level::~Level(){
    for (size_t i = 0; i < mondes.size(); i++){
        delete mondes[i];
    }
    
}

void Level::swap(std::vector<Monde*> &m){
    std::vector<Monde*> tmp = mondes;
    mondes = m;
    m= tmp;
}