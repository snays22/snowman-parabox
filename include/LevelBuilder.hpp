#ifndef LEVELBUILDER_HPP
#define LEVELBUILDER_HPP

#include <vector>
#include "Types.hpp"
#include "Position.hpp"

class Monde;
class Level;

class LevelBuilder {
private:
    std::vector<Monde*> mondes;
    int idCourant;

    LevelBuilder(const LevelBuilder&) = delete;
    LevelBuilder& operator=(const LevelBuilder&) = delete;


public:
    LevelBuilder();
    virtual ~LevelBuilder();

    LevelBuilder& addMonde(int idParent, int nbColonnes, int nbLignes);
    LevelBuilder& addBoite(int idMonde, Position pos, int idMondeInterieur);
    LevelBuilder& addBouleDeNeige(int idMonde, Position pos, TailleNeige t);
    LevelBuilder& addCible(int idMonde, Position pos, TypeCible forme);
    LevelBuilder& addBloc();
    LevelBuilder& addNeige();
    LevelBuilder& setJoueur();
    LevelBuilder& setMondeCourant(int id);
    Level build();

};


#endif