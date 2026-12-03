#ifndef LEVEL_HPP
#define LEVEL_HPP

#include <vector>
#include "Monde.hpp"
#include "Passage.hpp"


class Monde;
class LevelBuilder;

class Level {
private:
    int idCourant;

    std::vector<Monde*> mondes; // chaque monde = mondes[id]
    std::vector<Passage> chemin; // vide on est dans la racine
    // enregitre le chemin par lequel nous sommes passer 
    Level( int courant,  std::vector<Monde*> &m);
    friend class LevelBuilder;

public:
    Level(const Level& autre);

    Level& operator=(const Level& autre);

    void creerMonde(int colonnes, int lignes);
    Monde& operator[](int id);
    const Monde& operator[](int id) const;

    virtual ~Level();

    int getIdCourant() const {return idCourant;}
    void Level::setIdCourant(int id) {idCourant = id;}
    bool estResolut();
    bool idValide(int);
    void swap(std::vector<Monde*>&);

    void clear();

    //pour les passages entrer dans un monde et en sortir
    void entrer(int idParent, const Position& posBoite, int idFils); // on rajoute un chemin
    void sortir(); // dépile le dernier Passage et revient au monde parent
};

#endif