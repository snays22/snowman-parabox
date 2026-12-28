#include "Entite.hpp"
#include <stdexcept>

const int HAUTEURMAX =3;

using namespace std;

ostream& operator<<(ostream& out, const Entite& e) {
    e.afficher(out);   
    return out;
}

Entite::Entite(const Position &p): pos(p) {}

Entite::~Entite() {}

void Entite::setPosition(const Position & positon) { pos = positon; }

void Entite::afficher(ostream& out) const {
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
bool Entite::accueillir(Entite& ){
    return false;
}
bool Entite::estBonhomme() const
{return false;}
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
Boite::Boite(const Position& p, int id, Direction o): Bloc(p), idMondeInterieur(id), ouverture(o) {}
Entite* Boite::clone() const { return new Boite(getPosition(), idMondeInterieur, ouverture); }
void Boite::afficher(ostream& out) const {
Bloc::afficher(out);
    out << ", idMondeInterieur = " << idMondeInterieur;
}
// bool Boite::estEntrable() const
// {
//     return true;
// }

Position Boite::positionOuverture() const
{
    return getPosition() + deplacement(ouverture);
}

int Boite::getIdMondeInterieur() const
{
    return idMondeInterieur;
}
Direction Boite::getOuverture() const
{
    return ouverture;
}
// CLASSE NEIGE

BouleNeige::BouleNeige(const Position & p, TailleNeige taille) : Entite(p), pile{taille} {
   
}
Entite* BouleNeige::clone() const { return new BouleNeige(*this); }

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
    if (!estSeul()) 
       return false;
    TailleNeige& taille = pile[0];
    if(taille == TailleNeige::Grande)
        return false;

    taille = static_cast<TailleNeige>(static_cast<int>(taille) + 1);
    return true;
}
bool BouleNeige::diminuer() {
    if (!estSeul()) 
       return false;
    TailleNeige& taille = pile[0];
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
void BouleNeige::afficher(ostream& out) const {
    Entite::afficher(out);
    out << ", pile = " ;
    for(TailleNeige taille:pile)
        out<<" "<< static_cast<int>(taille);
}


TailleNeige  BouleNeige::getTailleHaut() const
{
    return pile.back();
}
bool BouleNeige::estSeul()const{
    return pile.size() == 1;

}
bool BouleNeige::estPlein() const{
    return pile.size() == HAUTEURMAX;
}
bool BouleNeige::estBonhomme() const{
    return pile == std::vector<TailleNeige>{TailleNeige::Grande,TailleNeige::Moyenne,TailleNeige::Petite};
}
void BouleNeige::empiler(TailleNeige taille ){
    if(estPlein())
        throw std::logic_error(" Entite.cpp | BouleNeige :: empiler : La boule est deja pleine");
     pile.push_back(taille);
}
const std::vector<TailleNeige>& BouleNeige::getPile() const{
    return pile;
}
bool BouleNeige::accueillir(Entite & arrivant){

    BouleNeige *boule= dynamic_cast<BouleNeige*>(&arrivant) ;

    if(boule == nullptr || pile.size() + boule->getPile().size() > HAUTEURMAX)
        return false;

    //la boule arrivante doit etre plus petite 
    if(static_cast<int>(boule->getTailleHaut()) >= 
        static_cast<int>(getTailleHaut())) return false;


    for(TailleNeige t: boule->getPile())
        empiler(t);
        
    return true;
         
}
