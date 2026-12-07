#include "Cible.hpp"
#include "Monde.hpp"
#include "Entite.hpp"

Cible::Cible(int id, const Position &pos, TypeCible type) :idMonde{id}, position{pos}, type{type} {}

const Position &Cible::getPosition() const
{
    return position;
}

TypeCible Cible::getType() const
{
    return type ;
}

bool Cible::estSatisfaite(const Monde &monde) const
{
    if(!monde.contient(position)) return false;

    // recuperation de l'entité sur la case

    const Entite* entite = monde[position].getEntite();

    if(entite == nullptr) return false;

    switch (type) // le type attendu de la cible
    {
    case TypeCible::Carre :
        return entite->getForme() == FormeObjet::Carre;
    case TypeCible::Rond :
        return entite->getForme() == FormeObjet::Rond;
    case TypeCible::Personne:
        return entite->getForme()== FormeObjet::Personne;
    }
    

    return false;
}
