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
    grille{autre.grille} 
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

Monde::~Monde()
{
}
