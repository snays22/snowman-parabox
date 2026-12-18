#include "Level.hpp"
#include "Monde.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;

Level::Level(int courant, vector<Monde*> &m, vector<Cible> obj ) : idCourant{courant} {
    mondes.swap(m);
    objectifs.swap(obj);
}

//copie profonde
Level::Level(const Level &autre): 
    idCourant{autre.idCourant}, objectifs{autre.objectifs},chemin{autre.chemin}
{
    mondes.reserve(autre.mondes.size());
    for( const Monde * m : autre.mondes) 
        mondes.push_back(new Monde(*m));
        
}

bool Level::idValide(int id) const {
    return id >= 0 && id < static_cast<int>(mondes.size());
}

void Level::clear(){
    for(Monde *m : mondes){
        delete m;
    }
    mondes.clear();
}

Level &Level::operator=(const Level &autre)
{
    if(this == &autre) return *this;
    vector<Monde*> copie;
    copie.reserve(autre.mondes.size());
    for (const Monde* m : autre.mondes) copie.push_back(new Monde(*m));
    
    clear();

    mondes = copie;
    idCourant = autre.idCourant;
    objectifs = autre.objectifs;
    chemin = autre.chemin;

    return *this;
}

Monde &Level::operator[](int id){
    if(!idValide(id))
        throw out_of_range("Id hors de l'Univers");
    return *mondes[id];
}

const Monde &Level::operator[](int id) const{
    if(!idValide(id))
        throw out_of_range("Id hors de l'Univers");
    return *mondes[id];
}

Level::~Level(){ clear();}


bool Level::estResolut(){
    for (Cible c :objectifs){
        if(!c.estSatisfaite(getMonde(c.getIdMonde()))) return false;
    }
    return true;
}

void Level::entrer(const Position &posBoite, int idFils){
    chemin.push_back({idCourant, posBoite});
    idCourant = idFils;
}

void Level::sortir() {
    if(chemin.empty()) return;
    idCourant = chemin.back().idMondeParent;
    chemin.pop_back();
}