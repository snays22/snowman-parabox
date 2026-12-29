#include "Entite.hpp"
#include "LevelBuilder.hpp"
#include "Level.hpp"
#include "Cible.hpp"

#include <iostream>
#include <stdexcept>

using namespace std;

Level LevelBuilder::build()
{
    if (mondes.empty())
        throw logic_error("LevelBuilder : aucun monde");

    if (!idValide(idCourant))
        throw logic_error("LevelBuilder : monde courant inconnu");

    for (const Monde* m : mondes) {
        verifierPassagesMonde(*m);
        verifierObjetsMonde(*m);
    }

    verifierObjectifs();

    return Level(idCourant, mondes, objectifs);
}

LevelBuilder::LevelBuilder() : idCourant{0}{}

LevelBuilder::~LevelBuilder(){
    for (size_t i = 0; i < mondes.size(); i++)
    {
        delete mondes[i];
    }

    mondes.clear();
    
}

LevelBuilder& LevelBuilder::addMonde(int idParent, int nbColonnes, int nbLignes){
    int id = static_cast<int>(mondes.size());
    mondes.push_back(new Monde( id, idParent, nbColonnes, nbLignes));
    if(idParent == AUCUN_PARENT){
        idCourant = id;
    }

    return *this;
}

bool LevelBuilder::idValide(int idMonde) const {
    return idMonde >= 0 && idMonde < static_cast<int>(mondes.size()) ;

}

void LevelBuilder::verifierParent(const Monde& m) const
{
    int parent = m.getIdParent();

    if (parent != -1 && !idValide(parent))
        throw logic_error("LevelBuilder : monde parent inconnu");
}

void LevelBuilder::verifierPassagesMonde(const Monde& m) const
{
    verifierParent(m);

    for (Entite* e : m.getEntites()) {
        const Boite* b = dynamic_cast<const Boite*>(e);

        if (b != nullptr)
            verifierBoite(m, *b);
    }
}

void LevelBuilder::verifierBoite(const Monde& m, const Boite& b) const
{
    int id = b.getIdMondeInterieur();

    if (!idValide(id))
        throw logic_error("LevelBuilder : monde destination inconnu");

    const Monde& destination = *mondes[id];

    if (id != m.getId())
        verifierBoiteRetour(destination);

    verifierEntree(m, b);
}

void LevelBuilder::verifierBoiteRetour(const Monde& destination) const
{
    for (Entite* e : destination.getEntites()) {
        if (dynamic_cast<const Boite*>(e) != nullptr)
            return;
    }

    throw logic_error("LevelBuilder : boite manquante dans le monde destination");
}

void LevelBuilder::verifierEntree(const Monde& m, const Boite& b) const
{
    Position entree = b.positionOuverture();

    if (!m.contient(entree))
        throw logic_error("LevelBuilder : passage hors monde");

    if (m[entree].getSol() == Sol::Mur)
        throw logic_error("LevelBuilder : passage face a un mur");
}

LevelBuilder::Ressources LevelBuilder::compterRessources(const Monde& m) const
{
    Ressources r;

    // Compter les entités
    for (Entite* e : m.getEntites()) {

        // Compter uniquement les blocs ordinaires, pas les boîtes
        if (dynamic_cast<const Bloc*>(e) != nullptr &&
            dynamic_cast<const Boite*>(e) == nullptr){
            r.carres++;
        }
        const BouleNeige* boule = dynamic_cast<const BouleNeige*>(e);

        if (boule == nullptr)
            continue;

        for (TailleNeige taille : boule->getPile()) {
            switch (taille) {
                case TailleNeige::Petite:
                    r.petites++;
                    break;

                case TailleNeige::Moyenne:
                    r.moyennes++;
                    break;

                case TailleNeige::Grande:
                    r.grandes++;
                    break;
            }
        }
    }

    // Compter la neige présente sur le sol
    for (int y = 0; y < m.getNBLignes(); y++) {
        for (int x = 0; x < m.getNBColonnes(); x++) {

            if (m[Position{x, y}].getSol() == Sol::Neige)
                r.neige++;
        }
    }

    return r;
}

void LevelBuilder::verifierObjetsMonde(const Monde& m) const
{
    Ressources r = compterRessources(m);

    int carres = 0;
    int rondes = 0;

    for (const Cible& c : m.getCibles()) {
        if (c.getType() == TypeCible::Carre)
            carres++;
        else if (c.getType() == TypeCible::Rond)
            rondes++;
    }

    if (r.carres < carres)
        throw logic_error("LevelBuilder : pas assez d'objets carres");

    int totalBoules = r.petites + r.moyennes + r.grandes;

    if (totalBoules < 3 * rondes)
        throw logic_error("LevelBuilder : pas assez de boules de neige");

    int neigeNecessaire =
        max(0, rondes - r.grandes)
        + max(0, 2 * rondes - r.grandes - r.moyennes);

    if (r.neige < neigeNecessaire)
        throw logic_error("LevelBuilder : pas assez de neige au sol");

}
void LevelBuilder::verifierObjectifs() const
{
    if (objectifs.empty())
        throw logic_error("LevelBuilder : aucune cible");

    int personnes = 0;

    for (const Cible& c : objectifs) {
        if (!idValide(c.getIdMonde()))
            throw logic_error("LevelBuilder : cible vers un monde inconnu");

        if (c.getType() == TypeCible::Personne)
            personnes++;
    }

    if (personnes > 1)
        throw logic_error("LevelBuilder : plusieurs cibles Personne");
}

LevelBuilder& LevelBuilder::modifierSol(int idMonde, Position pos, Sol sol){
    if(!idValide(idMonde)) throw std::invalid_argument("LevelBuilder::modifierSol :monde inconnu");
   
    (*mondes[idMonde]).modifierSol(pos,sol);

    return *this;
}


LevelBuilder& LevelBuilder::ajouteEntite(int idMonde, Entite * entite){
    if(!idValide(idMonde)){
        delete entite;
        throw std::invalid_argument(" LevelBuilder:: ajouterEntite :monde inconnu");    
    }

    try {
        mondes[idMonde]->ajouterEntite(entite);
    }
    catch(const std::exception& e){
        delete entite; throw;
    }

    return *this;
}

LevelBuilder& LevelBuilder::addBoite(int idMonde, Position pos, int idMondeInterieur, Direction ouverture){
    return ajouteEntite(idMonde, new Boite(pos,idMondeInterieur, ouverture ));
}


LevelBuilder& LevelBuilder::addBouleDeNeige(int idMonde, Position pos, TailleNeige t){
    return ajouteEntite(idMonde, new BouleNeige(pos, t));
}
LevelBuilder& LevelBuilder::addCible(int idMonde, Position pos, TypeCible forme){
    if(!idValide(idMonde)) throw std::invalid_argument("LevelBuilder::addCible :monde inconnu");

    Cible cible{idMonde, pos, forme};

    mondes[idMonde]->ajouterCible(cible);
    objectifs.push_back(cible);

    return *this;
}


LevelBuilder& LevelBuilder::addBloc(int idMonde, Position pos){
    return ajouteEntite(idMonde, new Bloc(pos));
}

LevelBuilder& LevelBuilder::addNeige(int idMonde, Position pos){
    return modifierSol(idMonde, pos, Sol::Neige);
}

LevelBuilder& LevelBuilder::addJoueur(int idMonde, Position pos){
    if(!idValide(idMonde)) throw std::invalid_argument("LevelBuilder::addJoueur :monde inconnu");

    Joueur *j = new Joueur{pos};

    return ajouteEntite(idMonde, j);
}


LevelBuilder& LevelBuilder::setMondeCourant(int id){
    if(!idValide(id)) throw std::invalid_argument("LevelBuilder:: setMondeCourant :monde inconnu");
    idCourant = id;
    return *this;
}


LevelBuilder& LevelBuilder::addMur(int idMonde, Position pos){
    return modifierSol(idMonde, pos, Sol::Mur);
}

LevelBuilder &LevelBuilder::addChaud(int idMonde, Position pos)
{
    return modifierSol(idMonde, pos, Sol::Chaud);
}
