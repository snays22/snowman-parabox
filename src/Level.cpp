#include "Level.hpp"
#include "Monde.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;

static const int PROFONDEUR_MAX = 10; // au-delà : boucle de boite, mouvement refuser

Level::Level(int courant, vector<Monde*> &m, vector<Cible> obj ) : idCourant{courant} {
    mondes.swap(m);
    objectifs.swap(obj);
}

//copie profonde
Level::Level(const Level &autre): 
    idCourant{autre.idCourant}, objectifs{autre.objectifs},chemin{autre.chemin}
{
    mondes.reserve(autre.mondes.size());
    for( const Monde * m : autre.mondes) 
        mondes.push_back(new Monde(*m));
        
}

bool Level::idValide(int id) const {
    return id >= 0 && id < static_cast<int>(mondes.size());
}

void Level::clear(){
    for(Monde *m : mondes){
        delete m;
    }
    mondes.clear();
}

Level &Level::operator=(const Level &autre)
{
    if(this == &autre) return *this;
    vector<Monde*> copie;
    copie.reserve(autre.mondes.size());
    for (const Monde* m : autre.mondes) copie.push_back(new Monde(*m));
    
    clear();

    mondes = copie;
    idCourant = autre.idCourant;
    objectifs = autre.objectifs;
    chemin = autre.chemin;

    return *this;
}

Monde &Level::operator[](int id){
    if(!idValide(id))
        throw out_of_range(" Level::operator[] : Id hors de l'Univers");
    return *mondes[id];
}

const Monde &Level::operator[](int id) const{
    if(!idValide(id))
        throw out_of_range("Level::operator[] : Id hors de l'Univers");
    return *mondes[id];
}

Level::~Level(){ clear();}


bool Level::estResolut(){
    for (Cible c :objectifs){
        if(!c.estSatisfaite(getMonde(c.getIdMonde()))) return false;
    }
    return true;
}

bool Level::deplacerJoueur(Direction d){
    Entite * joueur = (*this)[idCourant].getJoueur();
    if (joueur==nullptr) return false;

    Deplacement depart{
        idCourant,
        joueur->getPosition(),
        d,
        chemin, 0
    };

    Deplacement dest;

    if(!pousser(depart, dest)) return false;

    idCourant = dest.idMonde;
    chemin = dest.chemin;
    
    return true;
}

bool Level::pousser(const Deplacement &depart, Deplacement &dest){
    Deplacement suivant = depart;
    suivant.pos = depart.pos + deplacement(depart.direction);
    suivant.profondeurRecursion++;

    if(!trouverPlace(suivant, dest)) return false;

    deplacer(depart, dest);
    return true;
}

bool Level::trouverPlace(const Deplacement &depart, Deplacement &dest){
    if (depart.profondeurRecursion > PROFONDEUR_MAX)
        return false;
    if(!idValide(depart.idMonde)) return false;

    Monde& monde = (*this)[depart.idMonde];

    if(!monde.contient(depart.pos)) return false;

    const Case & c = monde[depart.pos];
    if(c.getSol() == Sol::Mur) return false;

    Entite * obstacle = c.getEntite();
    // la case est libre
    if(obstacle == nullptr){
        dest = depart;
        return true;
    }

    //Cas Particulier : boule de neige
    BouleNeige* bouleObstacle = dynamic_cast<BouleNeige*>(obstacle);
    if(bouleObstacle !=nullptr){
        if(fusionPossible(depart)){
            dest = depart;
            return true;
        }
            
    }
    // l'obstacle peut etre pousser
    if (obstacle->estPoussable()){
        Deplacement obstacleDepart = depart;
        obstacleDepart.pos = obstacle->getPosition();
        obstacleDepart.profondeurRecursion++;

        Deplacement obstacleDest;

        if(pousser(obstacleDepart, obstacleDest)){
            dest = depart;
            return true;
        }
    }

    //le joueur peut entrer dans une boite 
    if(obstacle->estEntrable())
        return entrerDansBoite(depart, dest);

    return false;
}

bool Level::entrerDansBoite(const Deplacement &depart, Deplacement &dest)
{
    if (chemin.empty() == false &&
        chemin.back().idMondeParent == depart.idMonde &&
        chemin.back().positionBoite == depart.pos)
    {
        dest.idMonde = depart.idMonde;
        dest.pos = chemin.back().positionBoite;
        dest.chemin = depart.chemin;
        dest.chemin.pop_back();
        dest.direction = depart.direction;
        dest.profondeurRecursion = depart.profondeurRecursion + 1;
        return true;
    }

    Monde& monde = (*this)[depart.idMonde];

    Boite* boite = dynamic_cast<Boite*>(monde[depart.pos].getEntite());

    if (boite == nullptr) return false;

    int idFils = boite->getIdMondeInterieur();

    if (!idValide(idFils)) return false;

    dest.idMonde = idFils;
    dest.pos = (*this)[idFils].positionEntree();
    dest.direction = depart.direction;
    dest.chemin = depart.chemin;
    dest.chemin.push_back({depart.idMonde, depart.pos});
    dest.profondeurRecursion = depart.profondeurRecursion + 1;

    return true;
}


void Level::deplacer(const Deplacement &depart, const Deplacement &dest)
{
    Monde & mondeDepart = (*this)[depart.idMonde];
    Monde & mondeArrivee = (*this)[dest.idMonde];

    Entite* entite = mondeDepart[depart.pos].getEntite();

    if(entite == nullptr)
        throw runtime_error("Level::deplacer : Aucune entite a deplacer");

    if(!mondeArrivee.contient(dest.pos))
        throw runtime_error("Level::deplacer : Position d'arrivee invalide");

    // Cas particulier : fusion boules de neige
    BouleNeige* bouleArrivante = dynamic_cast<BouleNeige*>(entite);
    BouleNeige* bouleObstacle = dynamic_cast<BouleNeige*>(mondeArrivee[dest.pos].getEntite());

    if(bouleArrivante != nullptr && bouleObstacle != nullptr){
        if(bouleObstacle->accueillir(*bouleArrivante)){
            mondeDepart.supprimerEntite(depart.pos);
            return;
        }
    }

    if(!mondeArrivee[dest.pos].estLibre())
        return;

    // Déplacement dans un autre monde
    if (depart.idMonde != dest.idMonde){

        // Seul le joueur peut changer de monde
        if(entite->getForme() != FormeObjet::Personne)
            return;

        Entite * joueur = mondeDepart[depart.pos].retirerEntite();

        joueur->setPosition(dest.pos);
        mondeArrivee[dest.pos].setEntite(joueur);

        idCourant = dest.idMonde;
        chemin = dest.chemin;

    } else {
        mondeDepart.deplacerEntite(depart.pos, dest.pos);
    }

    appliquerSol(dest);
}

void Level::appliquerSol(const Deplacement &deplacement)
{
    Monde& monde = (*this)[deplacement.idMonde];
    Case & c = monde[deplacement.pos];
    Entite* entite = c.getEntite();

    if(entite == nullptr) return;

    if(c.getSol() == Sol::Neige && entite->absorberNeige()){
        c.setSol(Sol::Vide);
    } else if (c.getSol() == Sol::Chaud && entite->fondre())
    {
        monde.supprimerEntite(deplacement.pos);
    }
    
}

bool Level::fusionPossible(const Deplacement &depart) const {
    if(!idValide(depart.idMonde)) return false;
    const Monde& monde = (*this)[depart.idMonde];

    if(!monde.contient(depart.pos)) return false;

    Entite* obstacle = monde[depart.pos].getEntite();
    BouleNeige * bouleObstacle = dynamic_cast<BouleNeige*>(obstacle);

    if(bouleObstacle ==  nullptr) return false;

    Position posArrivante = depart.pos - deplacement(depart.direction);

    if(!monde.contient(posArrivante)) return false;

    Entite* entiteArrivante = monde[posArrivante].getEntite();
    BouleNeige * bouleArrivante = dynamic_cast<BouleNeige*>(entiteArrivante);

    if(bouleArrivante == nullptr) return false;

  // Vérifier que la capacité maximale n'est pas dépassée.
    if(bouleObstacle->getPile().size() + bouleArrivante->getPile().size() > 3)
        return false;

    // La boule arrivante doit être plus petite que celle qui accueille.
    if(static_cast<int>(bouleArrivante->getTailleHaut()) >=
       static_cast<int>(bouleObstacle->getTailleHaut()))
        return false;

    return true;
}
