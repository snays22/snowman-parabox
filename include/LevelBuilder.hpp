#ifndef LEVELBUILDER_HPP
#define LEVELBUILDER_HPP

#include <vector>
#include "Types.hpp"
#include "Position.hpp"

class Monde;
class Level;
class Cible;

class LevelBuilder {
private:
    std::vector<Cible> objectifs; // les conditions pour réussir un level
    std::vector<Monde*> mondes;
    int idCourant;

    LevelBuilder(const LevelBuilder&) = delete;
    LevelBuilder& operator=(const LevelBuilder&) = delete;

    bool idValide(int idMonde) const; // si l'id du monde est bien compris dans le level.
    bool verifierPassage() const;
    bool verifierBoiteRetour() const;

    LevelBuilder& ajouteEntite(int idMonde, Entite * entite);
    LevelBuilder& modifierSol(int idMonde, Position pos, Sol sol);
public:
    LevelBuilder();
    virtual ~LevelBuilder();
    
    LevelBuilder& addMonde(int idParent, int nbColonnes, int nbLignes);
    LevelBuilder& addBoite(int idMonde, Position pos, int idMondeInterieur, Direction ouverture=Direction::Haut);
    LevelBuilder& addBouleDeNeige(int idMonde, Position pos, TailleNeige t);
    LevelBuilder& addCible(int idMonde, Position pos, TypeCible forme);
    LevelBuilder& addBloc(int idMonde, Position pos);
    LevelBuilder& addNeige(int idMonde, Position pos);
    LevelBuilder& addJoueur(int idMonde, Position pos);
    LevelBuilder& setMondeCourant(int id);
    LevelBuilder& addMur(int idMonde, Position pos);
    LevelBuilder& addChaud(int idMonde, Position pos);
    Level build();

};


#endif