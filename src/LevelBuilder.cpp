#include "Entite.hpp"
#include "LevelBuilder.hpp"
#include "Level.hpp"
#include "Cible.hpp"

Level LevelBuilder::build(){
    Level niveau(idCourant, mondes);
    return niveau;
}

LevelBuilder::LevelBuilder() : idCourant{-1}{}

LevelBuilder::~LevelBuilder(){
    for (size_t i = 0; i < mondes.size(); i++)
    {
        delete mondes[i];
    }

    mondes.clear();
    
}

LevelBuilder& LevelBuilder::addMonde(int idParent, int nbColonnes, int nbLignes){
    int id = mondes.size();

    Monde * monde = new Monde(idParent, id, nbColonnes, nbLignes);
    mondes.push_back(monde);
    if(idParent == -1){
        idCourant = id;
    }

    return *this;
}

bool LevelBuilder::verifId(int idMonde){
    return !(idMonde < 0 || idMonde >= (int)mondes.size()) ;

}

LevelBuilder& LevelBuilder::modifierSol(int idMonde, Position pos, Sol sol){
    if(!verifId(idMonde)) return *this;
   
    (*mondes[idMonde]).modifierSol(pos,sol);

    return *this;
}


LevelBuilder& LevelBuilder::ajouteEntite(int idMonde, Entite * entite){
    if(!verifId(idMonde)){
        delete entite;
        return *this;
    }

    (*mondes[idMonde])[entite->getPosition()].setEntite(entite);

    return *this;
}

LevelBuilder& LevelBuilder::addBoite(int idMonde, Position pos, int idMondeInterieur){
    return ajouteEntite(idMonde, new Boite(pos,idMondeInterieur ));
}


LevelBuilder& LevelBuilder::addBouleDeNeige(int idMonde, Position pos, TailleNeige t){
    return ajouteEntite(idMonde, new BouleNeige(pos, t));
}
LevelBuilder& LevelBuilder::addCible(int idMonde, Position pos, TypeCible forme){
    if(!verifId(idMonde)) return *this;

    Cible cible{pos, forme};

    mondes[idMonde]->ajouteCible(cible);

    return *this;
}


LevelBuilder& LevelBuilder::addBloc(int idMonde, Position pos){
    return ajouteEntite(idMonde, new Bloc(pos));
}

LevelBuilder& LevelBuilder::addNeige(int idMonde, Position pos){
    return modifierSol(idMonde, pos, Sol::Neige);
}

LevelBuilder& LevelBuilder::addJoueur(int idMonde, Position pos){
    if(!verifId(idMonde)) return *this;

    Joueur *j = new Joueur{pos};

    (*mondes[idMonde])[pos].setEntite(j);

    return *this;
}


LevelBuilder& LevelBuilder::setMondeCourant(int id){
    if(!verifId(id)) return *this;
    idCourant = id;
    return *this;
}
