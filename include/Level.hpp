#ifndef LEVEL_HPP
#define LEVEL_HPP

#include <vector>
#include "Monde.hpp"
#include "Passage.hpp"
#include "Cible.hpp"


class LevelBuilder;

class Level {
private:
    // endroit où une entité atterit
    struct Deplacement {
        int idMonde;
        Position pos;
        Direction direction;
        std::vector<Passage> chemin;
        int profondeurRecursion;
    };

    int idCourant;
    std::vector<Monde*> mondes; // chaque monde = mondes[id]
    std::vector<Cible> objectifs; // les conditions pour réussir un level
    std::vector<Passage> chemin; // vide on est dans la racine
    // enregitre le chemin par lequel nous sommes passer 
    Level( int courant, std::vector<Monde*> &m, const std::vector<Cible> obj);
    friend class LevelBuilder;

    //mouvement (on ne fait rien si case indisponible)
    bool pousser(const Deplacement& depart, Deplacement & dest);
    bool trouverPlace(const Deplacement& depart, Deplacement & dest);
    bool entrerDansBoite(const Deplacement& depart, Deplacement & dest);
    void deplacer(const Deplacement& depart, const Deplacement & dest);
    void appliquerSol(const Deplacement& deplacement);
    bool fusionPossible(const Deplacement& depart) const;
public:
    Level(const Level& autre);

    Level& operator=(const Level& autre);
    Monde& operator[](int id);
    const Monde& operator[](int id) const;

    virtual ~Level();

    int getIdCourant() const {return idCourant;}
    void setIdCourant(int id) {idCourant = id;}
    const std::vector<Passage>& getChemin() const {return chemin;}
    bool idValide(int) const;
    int size() const {return static_cast<int>(mondes.size());}
    const Monde & getMonde(int id) const {return *mondes[id];}
    void clear();

    //pour les passages entrer dans un monde et en sortir
    bool estResolut();
    bool deplacerJoueur(Direction d);
};

#endif