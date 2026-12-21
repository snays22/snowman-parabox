

#ifndef JEU_HPP
#define JEU_HPP

#include "Historique.hpp"
#include "Level.hpp"

class Jeu
{
private:
    Historique history;
    Level level;
public:
    Jeu(/* args */);
    ~Jeu();

    void undo() {history.undo(level);}
    void redo() {history.redo(level);}
};




#endif