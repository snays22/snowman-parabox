#include "Entite.hpp"
#include <stdexcept>

static const char* nomType(TypeEntite t) {
    switch (t) {
        case TypeEntite::Joueur: return "Joueur";
        case TypeEntite::Bloc:   return "Bloc";
        case TypeEntite::Boite:  return "Boite";
        case TypeEntite::Boule:  return "BouleNeige";
    }
    return "?";
}

std::ostream& operator<<(std::ostream& out, const Entite& e) {
    e.afficher(out);   // liaison dynamique
    return out;
}

Entite::Entite(Position p, TypeEntite type, bool poussable, bool entrable)
    : pos(p), type(type), poussable(poussable), entrable(entrable) {}
Entite::~Entite() {}

void Entite::setPosition(int nx, int ny) { pos = {nx, ny}; }

void Entite::afficher(std::ostream& out) const {
    out << nomType(type) << " (" << pos.x << "," << pos.y << "), "
        << "poussable = " << poussable
        << ", entrable = " << entrable;
}

Joueur::Joueur(Position p) : Entite(p, TypeEntite::Joueur, false, false) {}
Entite* Joueur::clone() const { return new Joueur(*this); }

Bloc::Bloc(Position p) : Entite(p, TypeEntite::Bloc, true, false) {}
Bloc::Bloc(Position p, TypeEntite type, bool entrable)
    : Entite(p, type, true, entrable) {}
Entite* Bloc::clone() const { return new Bloc(*this); }

Boite::Boite(Position p, int idMondeInterieur)
    : Bloc(p, TypeEntite::Boite, true), idMondeInterieur(idMondeInterieur) {}
Entite* Boite::clone() const { return new Boite(*this); }
void Boite::afficher(std::ostream& out) const {
    Bloc::afficher(out);
    out << ", idMondeInterieur = " << idMondeInterieur;
}

BouleNeige::BouleNeige(Position p, TailleNeige taille)
    : Entite(p, TypeEntite::Boule, true, false), taille(taille) {}
Entite* BouleNeige::clone() const { return new BouleNeige(*this); }

bool BouleNeige::grossir() {
    if (taille == TailleNeige::Grande) 
        throw std::out_of_range("La boule est deja grande");

    taille = static_cast<TailleNeige>(static_cast<int>(taille) + 1);
    return true;
}
bool BouleNeige::diminuer() {
    if (taille == TailleNeige::Petite) 
        throw std::out_of_range("La boule est deja trop petite");
    taille = static_cast<TailleNeige>(static_cast<int>(taille) - 1);
    return true;
}
void BouleNeige::afficher(std::ostream& out) const {
    Entite::afficher(out);
    out << ", taille = " << static_cast<int>(taille);
}