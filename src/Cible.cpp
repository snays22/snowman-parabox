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
        return entite->getType() == TypeEntite::Bloc;
    case TypeCible::Rond :
        return entite->getType() == TypeEntite::Boule;
    
    case TypeCible::Quelconque :
        return entite->getType() == TypeEntite::Joueur ||
        entite->getType() == TypeEntite::Bloc ||
        entite->getType() == TypeEntite::Boule;
    }

    return false;
}
