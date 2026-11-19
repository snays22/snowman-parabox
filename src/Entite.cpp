#include "Entite.hpp"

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

Entite::Entite(int x, int y, TypeEntite type, bool poussable, bool entrable)
    : x(x), y(y), type(type), poussable(poussable), entrable(entrable) {}
Entite::~Entite() {}

void Entite::setPosition(int nx, int ny) { x = nx; y = ny; }

void Entite::afficher(std::ostream& out) const {
    out << nomType(type) << " (" << x << "," << y << "), "
        << "poussable = " << poussable
        << ", entrable = " << entrable;
}

Joueur::Joueur(int x, int y) : Entite(x, y, TypeEntite::Joueur, false, false) {}
Entite* Joueur::clone() const { return new Joueur(*this); }

Bloc::Bloc(int x, int y) : Entite(x, y, TypeEntite::Bloc, true, false) {}
Bloc::Bloc(int x, int y, TypeEntite type, bool entrable)
    : Entite(x, y, type, true, entrable) {}
Entite* Bloc::clone() const { return new Bloc(*this); }

Boite::Boite(int x, int y, int idMondeInterieur)
    : Bloc(x, y, TypeEntite::Boite, true), idMondeInterieur(idMondeInterieur) {}
Entite* Boite::clone() const { return new Boite(*this); }
void Boite::afficher(std::ostream& out) const {
    Bloc::afficher(out);
    out << ", idMondeInterieur = " << idMondeInterieur;
}

BouleNeige::BouleNeige(int x, int y, TailleNeige taille)
    : Entite(x, y, TypeEntite::Boule, true, false), taille(taille) {}
Entite* BouleNeige::clone() const { return new BouleNeige(*this); }

bool BouleNeige::grossir() {
    if (taille == TailleNeige::Grande) return false;
    taille = static_cast<TailleNeige>(static_cast<int>(taille) + 1);
    return true;
}
bool BouleNeige::diminuer() {
    if (taille == TailleNeige::Petite) return false;
    taille = static_cast<TailleNeige>(static_cast<int>(taille) - 1);
    return true;
}
void BouleNeige::afficher(std::ostream& out) const {
    Entite::afficher(out);
    out << ", taille = " << static_cast<int>(taille);
}