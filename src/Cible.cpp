#include "Cible.hpp"

Cible::Cible(const Position &pos, TypeCible type)
{
}

const Position &Cible::getPosition() const
{
    // TODO: insérer une instruction return ici
}

TypeCible Cible::getType() const
{
    return TypeCible();
}

bool Cible::estSatisfaite(const Monde &monde) const
{
    return false;
}
