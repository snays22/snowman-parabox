#include "Monde.hpp"
#include<stdexcept>



Monde::Monde(int id, int parent ,int c, int l): id{id}, idParent{parent},nbColonnes{c}, nbLignes{l},grille(nbLignes,std::vector<Case>(nbColonnes))
{}
Monde::~Monde()
{
    for(Entite *e: entites)
        delete e;
}
void Monde::ajouterEntite(Entite *entite)
{
    if (entite == nullptr)
    {
        throw std::runtime_error("L'objet esr nul.");
    }
    if(!(*this)[entite->getPosition()].estLibre())
        {
            throw std::runtime_error("La case n'est pas libre.");
        }
    (*this)[entite->getPosition()].setEntite(entite);
    entites.push_back(entite);
    

}
/* on recupere l'objet qui se trouve dans la case depart,*/
void Monde::deplacerEntite(const Position& depart, const Position& arrivee )
{
    Entite *e = (*this)[depart].getEntite();
    if(e == nullptr)
        throw std::runtime_error("IL n'ya pas d'objet à déplacer");
    
    if(!(*this)[arrivee].estLibre())
        throw std::runtime_error("la case n'est pas libre");
            
    (*this)[arrivee].setEntite(e);
    (*this)[depart].setEntite(nullptr);
    e->setPosition(arrivee);
    
}
void Monde::ajouterCible(const Cible& cible)
{
    if(!contient(cible.getPosition()) )
        throw std::out_of_range (" La position de la cible nest pas dans la grille.");
    if ((*this)[cible.getPosition()].getSol() == Sol::Mur)
        throw std::runtime_error("Une cible ne peut pas etre sur un mur");
    cibles.push_back(cible);
}
bool Monde::estMondePrincipal()const
{
    return idParent == AUCUN_PARENT;
}
const std::vector<Cible>& Monde::getCibles() const   
{
    return cibles;
}
const std::vector<Entite*>& Monde::getEntites() const
{
    return entites;
}

     
int Monde::getNBLignes() const
{
        return nbLignes;
}
int Monde::getNBColonnes() const
{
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
Entite* Monde::getJoueur() const
{
    for(Entite *e: entites)
    {
        if( e->getForme() == FormeObjet::Personne)
            return e;
    }
    return nullptr;
}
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

}
void Monde::supprimerEntite(const Position& p)
{
    Entite * e = (*this)[p].getEntite();
    if(e == nullptr)
    {
        throw std::runtime_error("Aucun objet a supprimer");
    }
    (*this)[p].setEntite(nullptr); //on vide la case
    for(std::size_t i=0; i<entites.size(); i++)
    {
        if(entites[i] == e)
         {
            entites.erase(entites.begin() + i); // on le retire du vector
            break;
         }
    }
    delete e; // on le detruit
}
bool Monde::estResolu() const
{
    for(const Cible & c : cibles )
    {
        if(!c.estSatisfaite(*this))
            return false;
    }
    return true;
}