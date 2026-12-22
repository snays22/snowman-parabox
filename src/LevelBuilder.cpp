#include "Entite.hpp"
#include "LevelBuilder.hpp"
#include "Level.hpp"
#include "Cible.hpp"

#include <iostream>
#include <stdexcept>

Level LevelBuilder::build(){
    //vérification de l'existence des mondes
    if(mondes.empty()) 
        throw std::logic_error("LevelBuilder::build :aucun monde");

    // Vérification du monde courant
    if(!idValide(idCourant)) 
        throw std::logic_error("monde courant inconnu");

    // vérification des cohérences entre id parent et monde interieur
    for (const Monde *m :  mondes){
        // Vérification de l'existense du monde parent
        int p = m->getIdParent();
        if(p!=-1 && !idValide(p)) 
            throw std::logic_error("LevelBuilder::build :parent inconnu");

        // Parcours des cases du monde pour trouver les boites
        for (int y = 0; y < m->getNBLignes(); y++){
            for (int x = 0; x < m->getNBColonnes(); x++){
                const Entite *e = (*m)[Position{x,y}].getEntite(); 
                const Boite *b = dynamic_cast<const Boite*>(e);
                
                if (b == nullptr) continue;

                int idDestination = b->getIdMondeInterieur();
                
                // Vérification de l'existense du monde de destination
                if (!idValide(idDestination))
                    throw std::logic_error( "LevelBuilder::build: boite vers un monde inexistant");


                // Vérification de la présence d'une boite retour
                // une boite qui pointe vers son propre monde fait exception
                if (idDestination == m->getId()){
                    // on vérifie tout de même que l'entée de la boite est accessible
                    Position entree = b->positionOuverture();

                    if(!mondes[idDestination]->contient(entree))
                        throw std::logic_error("LevelBuilder::build : passage hors monde (monde boucle)");


                    const Case& c = (*mondes[idDestination])[entree];

                    if(c.getSol() == Sol::Mur){
                        throw std::logic_error("LevelBuilder::build : passage de la boite face à un mur (monde boucle)");
                    }

                    continue;
                }
                
                const Monde* mondeDestination = mondes[idDestination];
                bool retourTrouve = false;

                //Recherche d'une boite retour dans le monde destination
                // qui pointe vers le monde de départ
                
                for (Entite *entiteRetour : mondeDestination->getEntites())
                {
                    const Boite *retour = dynamic_cast<const Boite*>(entiteRetour);

                    if(retour == nullptr) continue;

                    if(retour->getIdMondeInterieur() == m->getId()){
                        retourTrouve = true;
                        // Vérification du passage devant la boite retour
                        Position entree = retour->positionOuverture();

                        if(!mondes[idDestination]->contient(entree))
                            throw std::logic_error("LevelBuilder::build : passage hors monde");


                        const Case& c = (*mondes[idDestination])[entree];

                        if(c.getSol() == Sol::Mur){
                            throw std::logic_error("LevelBuilder::build : passage de la boite face à un mur");
                        }

                        break;
                    }
                }
                // Aucune boite retour trouvée
                if(!retourTrouve)
                throw std::logic_error("LevelBuilder::build : boite retour manquante");
                
            }
        }
        
    }
    // Vérification des objectifs

    if (objectifs.empty()) {
        throw std::runtime_error("LevelBuilder::build: Impossible de construire le niveau : aucune cible n'a été définie.");
    }

    for (const Cible& c : objectifs){
        if (!idValide(c.getIdMonde())){
            throw std::logic_error(" LevelBuilder::build : cible vers un monde inexistant");
        }
    }

    //construction du niveau après vérification
    Level l(idCourant, mondes, objectifs);
    return l;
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

bool LevelBuilder::verifierPassage() const{
    for (const Monde* monde : mondes){
        for(int y =0; y < monde->getNBLignes(); y++){
            for(int x =0 ; x < monde->getNBColonnes(); x++){
                Position pos{x,y};

                const Entite* entite = (*monde)[pos].getEntite();
                const Boite* boite = dynamic_cast<const Boite*>(entite);

                if(boite == nullptr) continue;

                int idInterieur = boite->getIdMondeInterieur();

                if(!idValide(idInterieur)) return false;

                const Monde& interieur = *mondes[idInterieur];
                bool retourTrouve =false;
                for(Entite* e : interieur.getEntites()){
                    const Boite * retour = dynamic_cast<const Boite*>(e);
                    
                    if(retour == nullptr) continue;
                    if(retour->getIdMondeInterieur() != monde->getId())
                        continue;
                    
                    Position entree = retour->positionOuverture();

                    if(!interieur.contient(entree)) continue;

                    const Case& caseEntree = interieur[entree];

                    if(caseEntree.getSol() == Sol::Mur) continue;

                    if(caseEntree.getEntite() != nullptr) continue;

                    retourTrouve = true;
                    break;
                }

                if(!retourTrouve) return false;
            }
        }
    }
    return true;
}

bool LevelBuilder::verifierBoiteRetour() const
{
    for (const Monde* m : mondes)
    {
        for (Entite* e : m->getEntites())
        {
            Boite * b = dynamic_cast<Boite*>(e);
            if (b == nullptr) continue;
           
           
        }
        
    }
    
    return false;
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
