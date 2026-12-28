

#ifndef JEU_HPP
#define JEU_HPP

#include "Historique.hpp"
#include "Level.hpp"
#include "Parser.hpp"

class Jeu
{
private:
    Historique history;
    Level level;
public:
    explicit Jeu();
    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;
    virtual ~Jeu();
    
    bool jouer(Direction d);
    void undo();
    void redo();
    bool niveauSuivant();
};




#endif