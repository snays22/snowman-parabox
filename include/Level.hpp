#ifndef LEVEL_HPP
#define LEVEL_HPP

#include <map>

class Monde;

class Level {
private:
    std::vector<Monde*> mondes; // chaque monde = mondes[id]
    int prochainID, idCourant;
public:
    Level();
    int creerMonde(int colonnes, int lignes);
    Monde& operator[](int id);
    const Monde& operator[](int id) const;
    ~Level();
};


#endif