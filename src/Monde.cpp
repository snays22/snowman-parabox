#include "Monde.hpp"
#include<stdexcept>
#include<vector>


Monde::Monde(int parent, int id ,int c, int l): 
    idParent{parent}, id{id}, nbColonnes{c}, nbLignes{l},grille(nbLignes,std::vector<Case>(nbColonnes)){}


//copie profonde
Monde::Monde(const Monde& autre) 
    : idParent{autre.idParent}, 
    id{autre.id}, nbColonnes{autre.nbColonnes},
    nbLignes{autre.nbLignes},
    grille{autre.grille} , cibles(autre.cibles)
{}

int Monde::getNBLignes() const{
    return nbLignes;
}
int Monde::getNBColonnes() const{
    return nbColonnes;
}
int Monde::getId()  const
{
    return id;
}
int Monde::getIdParent() const
{
    return idParent;
}
Case &Monde::operator[](const Position &p)
{
    if(!contient(p))
        throw std::out_of_range("Position hors du Monde");
    return grille[p.y][p.x];
            

}
const Case& Monde::operator[](const Position & p) const
{
    if(!contient(p))
        throw std::out_of_range("Position hors du Monde");
    return grille[p.y][p.x];
     
}
bool Monde::contient(const Position&  p) const
{
        return (p.x >= 0 && p.x < nbColonnes ) &&(p.y <nbLignes  && p.y >= 0);
}

void Monde::modifierSol(Position pos, Sol sol){
    if(!contient(pos)) return;
    if(!caseDisponible(pos)) return;

    (*this)[pos].setSol(sol);
}

Monde::~Monde()
{
}

void Monde::ajouteCible(const Cible &cible){
    Position pos = cible.getPosition();
    if(!contient(pos)){
        return;
    }

    if (!caseDisponible(pos)){
        return;
    }
    
    cibles.push_back(cible);
    (*this)[pos].setSol(Sol::Cible);
}

bool Monde::caseDisponible(Position pos) const {
    const Case& c = (*this)[pos];
    return c.getSol()== Sol::Vide && c.getEntite() == nullptr;
}
