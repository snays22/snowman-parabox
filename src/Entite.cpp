#include "Entite.hpp"
#include <stdexcept>



std::ostream& operator<<(std::ostream& out, const Entite& e) {
    e.afficher(out);   
    return out;
}

Entite::Entite(const Position &p): pos(p) {}

Entite::~Entite() {}

void Entite::setPosition(const Position & positon) { pos = positon; }

void Entite::afficher(std::ostream& out) const {
    out << " (" << pos.x << "," << pos.y << ")";
}
Position Entite::getPosition()const
{
    return pos;
}
bool Entite::absorberNeige()
{return false;}
bool Entite::fondre() 
{
    return false;
}
// CLASS JOUEUR
Joueur::Joueur(const Position & p) : Entite(p) {}
Entite* Joueur::clone() const { return new Joueur(*this); }
bool Joueur::estPoussable() const
{
    return false;  
}
bool Joueur::estEntrable()const
{
    return false;
}
FormeObjet Joueur::getForme() const{
    return FormeObjet::Personne;
}

//CLASSE BLOC
Bloc::Bloc(const Position & p) : Entite(p) {}
Entite* Bloc::clone() const { return new Bloc(*this); }
bool Bloc::estEntrable() const
{
    return false;
}
bool Bloc::estPoussable()const
{
    return true;
}
FormeObjet Bloc::getForme() const{

    return FormeObjet::Carre;
}

// CLASSE BOITE
Boite::Boite(const Position& p, int idMondeInterieur): Bloc(p), idMondeInterieur(idMondeInterieur) {}
Entite* Boite::clone() const { return new Boite(*this); }
void Boite::afficher(std::ostream& out) const {
Bloc::afficher(out);
    out << ", idMondeInterieur = " << idMondeInterieur;
}
bool Boite::estEntrable() const
{
    return true;
}
int Boite::getIdMondeInterieur()const
{
    return idMondeInterieur;
}
//CLASSE NEIGE

BouleNeige::BouleNeige(const Position & p, TailleNeige taille) : Entite(p), taille(taille) {}
Entite* BouleNeige::clone() const { return new BouleNeige(*this); }
TailleNeige BouleNeige::getTaille() const
{ return taille;}
 bool BouleNeige::estEntrable() const
 {
    return false;
 }
 bool BouleNeige::estPoussable() const
 {
    return true;
 }
 FormeObjet BouleNeige::getForme() const
 {
    return FormeObjet::Rond;
 }
bool BouleNeige::grossir() {
    if (taille == TailleNeige::Grande) 
       return false;

    taille = static_cast<TailleNeige>(static_cast<int>(taille) + 1);
    return true;
}
bool BouleNeige::diminuer() {
    if (taille == TailleNeige::Petite) 
        return false;
    taille = static_cast<TailleNeige>(static_cast<int>(taille) - 1);
    return true;
}
bool BouleNeige::absorberNeige()
{return grossir();}
// la boule rapetisse d'une taille.Renvoie true si elle est déja petite et doit donc disparaitre
bool BouleNeige::fondre()
{
    return !diminuer();
}
void BouleNeige::afficher(std::ostream& out) const {
    Entite::afficher(out);
    out << ", taille = " << static_cast<int>(taille);
}
