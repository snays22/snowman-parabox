#ifndef CIBLE_HPP
#define CIBLE_HPP

#include "Position.hpp"
#include "Types.hpp"

class Monde;

/* Une cible = une case à occuper par un certain type d'objet */

class Cible{
    private :
    Position position;
    TypeCible type;

    public : 
    Cible(const Position& pos, TypeCible type);
    const Position& getPosition() const;
    TypeCible getType() const;

    // vrai si la bonne entité se trouve sur la cible
    bool estSatisfaite( const Monde& monde) const;
};


#endif
