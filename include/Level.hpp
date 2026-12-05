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
    const std::vector<Cible> objectifs; // les conditions pour réussir un level
    std::vector<Monde*> mondes; // chaque monde = mondes[id]
    std::vector<Passage> chemin; // vide on est dans la racine
    // enregitre le chemin par lequel nous sommes passer 
    Level( int courant, std::vector<Monde*> &m, const std::vector<Cible> obj);
    friend class LevelBuilder;

public:
    Level(const Level& autre);

    Level& operator=(const Level& autre);
    Monde& operator[](int id);
    const Monde& operator[](int id) const;

    virtual ~Level();

    int getIdCourant() const {return idCourant;}
    void Level::setIdCourant(int id) {idCourant = id;}
    bool estResolut();
    bool idValide(int) const;
    int size() const {return static_cast<int>(mondes.size());}
    const Monde & getMonde(int id) const {return *mondes[id];}
    void clear();

    //pour les passages entrer dans un monde et en sortir
    void entrer(const Position& posBoite, int idFils); // on rajoute un chemin
    void sortir(); // dépile le dernier Passage et revient au monde parent
};

#endif