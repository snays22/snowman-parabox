#include "Monde.hpp"
#include<stdexcept>

using namespace std;


Monde::Monde(int id, int parent ,int c, int l)
    : id{id}, idParent{parent},nbColonnes{c}, nbLignes{l},
    grille(l,vector<Case>(c)) {}

bool Monde::caseDisponible(const Position& pos) const {
    const Case& c = (*this)[pos];
    return c.getSol()== Sol::Vide && c.getEntite() == nullptr;
}


void Monde::ajouterEntite(Entite *entite)
{
    if (entite == nullptr) throw runtime_error("L'objet est nul.");
    Case& c = (*this)[entite->getPosition()];
    if(!c.estLibre()) throw runtime_error("La case n'est pas libre.");
    c.setEntite(entite);
}

/* on recupere l'objet qui se trouve dans la case depart,*/
// void Monde::deplacerEntite(const Position& depart, const Position& arrivee )
// {
//     if((*this)[depart].getEntite() == nullptr)
//         throw runtime_error("IL n'y a pas d'objet à déplacer");
//     if(!(*this)[arrivee].estLibre())
//         throw runtime_error("la case n'est pas libre");
    
//     Entite *e = (*this)[depart].retirerEntite();     
//     (*this)[arrivee].setEntite(e);
//     e->setPosition(arrivee);
    
// }


void Monde::supprimerEntite(const Position& p)
{
    Entite * e = (*this)[p].retirerEntite();
    if(e == nullptr)
        throw runtime_error("Aucun objet a supprimer");
    delete e; 
}


void Monde::ajouterCible(const Cible& cible)
{
    if(!contient(cible.getPosition()) )
        throw out_of_range (" La position de la cible nest pas dans la grille.");
    if ((*this)[cible.getPosition()].getSol()== Sol::Mur)
        throw runtime_error("Une cible ne peux pas etre sur un mur");

    cibles.push_back(cible);
}

void Monde::modifierSol(Position pos, Sol sol){
    Case& c = (*this)[pos];
    if(sol==Sol::Mur && c.getEntite() != nullptr) 
        throw runtime_error("impossible de poser un mur sous une entité");
    c.setSol(sol);
}


bool Monde::estMondePrincipal()const
{
    return idParent == AUCUN_PARENT;
}
const vector<Cible>& Monde::getCibles() const   
{
    return cibles;
}
vector<Entite*> Monde::getEntites() const {
    vector<Entite*> res;
    for(const vector<Case>& ligne : grille)
        for(const Case& c : ligne)
            if(c.getEntite() != nullptr) res.push_back(c.getEntite());
    return res;
}

Entite* Monde::getJoueur() const
{
    for(Entite *e: getEntites())
        if( e->getForme() == FormeObjet::Personne) return e;

    return nullptr;
}

int Monde::getNBLignes() const
{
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
        throw out_of_range("Position hors du Monde");
    return grille[p.y][p.x];
            

}
const Case& Monde::operator[](const Position & p) const
{
    if(!contient(p))
        throw out_of_range("Position hors du Monde");
    return grille[p.y][p.x];
     
}
bool Monde::contient(const Position&  p) const {
    return (p.x >= 0 && p.x < nbColonnes ) &&(p.y <nbLignes  && p.y >= 0);
}
void Monde::deplacerEntite(const Position &depart, const Position &arrivee)
{
    if ((*this)[depart].getEntite() == nullptr)
        throw runtime_error("il n'y a pas d'objet à déplacer");

    if(!(*this)[arrivee].estLibre())
        throw runtime_error("La case n'est pas libre");

    Entite * e = (*this)[depart].retirerEntite();
    (*this)[arrivee].setEntite(e);
    e->setPosition(arrivee);
    
}
/*
bool Monde::deplacerJoueur(Direction d)
{
    Entite *joueur = getJoueur();
    if(joueur == nullptr)
        return false;

    return pousserObjet(joueur->getPosition(),d);

}
bool Monde::pousserObjet(const Position &p, Direction d)
{
    Position suivante = p + deplacement(d);
    if(!contient(suivante) || (*this)[suivante].getSol() == Sol::Mur)
        return false;

    Entite * obstacle = (*this)[suivante].getEntite();
    if(obstacle != nullptr)
    {
       //L'objet peut il accueillir l'objet qui avance? (empilement)
       Entite *arrivant = (*this)[p].getEntite();
       if(obstacle->accueillir(*arrivant))
        {
            supprimerEntite(p);
            return true;
        }
        if(!obstacle->estPoussable())
            return false;
        if(! pousserObjet(suivante,d))
            return false;
    }

    deplacerEntite(p, suivante);

    Case &arrive = (*this)[suivante];
    if(arrive.getSol() == Sol::Neige && arrive.getEntite()->absorberNeige())
        arrive.setSol(Sol::Vide);
    else if(arrive.getSol() == Sol::Chaud && arrive.getEntite()->fondre())
        supprimerEntite(suivante);
    return true;

}*/

Position Monde::positionEntree(int idMondeRetour) const {
    for (Entite * e: getEntites()){
        Boite * b = dynamic_cast<Boite*>(e);
        if( b != nullptr && b->getIdMondeInterieur() == idMondeRetour){
            Position pos = b->positionOuverture();

            if (contient(pos) && caseDisponible(pos)){
                return pos;
            }
            
        }
    }

    throw std::runtime_error("Aucune position d'entree valide trouver");
    
}