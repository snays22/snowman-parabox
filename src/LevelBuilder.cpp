#include "Entite.hpp"
#include "LevelBuilder.hpp"
#include "Level.hpp"
#include "Cible.hpp"

#include <stdexcept>

Level LevelBuilder::build(){
    if(mondes.empty()) throw std::logic_error("aucun monde");
    if(!idValide(idCourant)) throw std::logic_error("monde courant inconnu");
    // vérification des cohérences entre id parent et monde interieur
    for (const Monde *m :  mondes){
        int p = m->getIdParent();
        if(p!=-1 && !idValide(p)) throw std::logic_error("parent inconnu");
        for (int y = 0; y < m->getNBLignes(); y++){
            for (int x = 0; x < m->getNBColonnes(); x++){
                const Entite *e = (*m)[Position{x,y}].getEntite(); 
                const Boite *b = dynamic_cast<const Boite*>(e);

                if(b !=nullptr && !idValide(b->getIdMondeInterieur())){
                    throw std::logic_error("boite vers un monde inexistant");
                }
            }
        }
        
    }

    for (const Cible& c : objectifs){
        if (!idValide(c.getIdMonde())){
            throw std::logic_error("cibl vers un monde inexistant");
        }
    }
    
    
    
    Level l(idCourant, mondes, objectifs);
    return l;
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
    int id = static_cast<int>(mondes.size());
    mondes.push_back(new Monde(idParent, id, nbColonnes, nbLignes));
    if(idParent == AUCUN_PARENT){
        idCourant = id;
    }

    return *this;
}

bool LevelBuilder::idValide(int idMonde){
    return idMonde >= 0 && idMonde < static_cast<int>(mondes.size()) ;

}

LevelBuilder& LevelBuilder::modifierSol(int idMonde, Position pos, Sol sol){
    if(!idValide(idMonde)) throw std::invalid_argument("monde inconnu");
   
    (*mondes[idMonde]).modifierSol(pos,sol);

    return *this;
}


LevelBuilder& LevelBuilder::ajouteEntite(int idMonde, Entite * entite){
    if(!idValide(idMonde)){
        delete entite;
        throw std::invalid_argument("monde inconnu");    
    }

    try {
        mondes[idMonde]->ajouterEntite(entite);
    }
    catch(const std::exception& e){
        delete entite; throw e;
    }

    return *this;
}

LevelBuilder& LevelBuilder::addBoite(int idMonde, Position pos, int idMondeInterieur){
    return ajouteEntite(idMonde, new Boite(pos,idMondeInterieur ));
}


LevelBuilder& LevelBuilder::addBouleDeNeige(int idMonde, Position pos, TailleNeige t){
    return ajouteEntite(idMonde, new BouleNeige(pos, t));
}
LevelBuilder& LevelBuilder::addCible(int idMonde, Position pos, TypeCible forme){
    if(!idValide(idMonde)) throw std::invalid_argument("monde inconnu");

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
    if(!idValide(idMonde)) throw std::invalid_argument("monde inconnu");

    Joueur *j = new Joueur{pos};

    return ajouteEntite(idMonde, j);
}


LevelBuilder& LevelBuilder::setMondeCourant(int id){
    if(!idValide(id)) throw std::invalid_argument("monde inconnu");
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
