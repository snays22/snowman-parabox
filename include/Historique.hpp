#ifndef HISTORIQUE_HPP
#define HISTORIQUE_HPP

#include "Level.hpp"
#include <stack>


class Historique {
    private :
        std::stack<Level> undoStack; // ctrl + Z état pour revenir en arrière
        std::stack<Level> redoStack; // ctrl + Y (etat que l'on avait annulé mais qu'on rejoue)

    public : 
    Historique() = default;
    Historique(const Historique&) = delete;
    Historique& operator=(const Historique&) = delete;

    void sauvegarder(const Level&); //méthode à appeler avant un coup
    bool undo(Level& courant);
    bool redo(Level& courant);

    bool peutUndo() const;
    bool peutRedo() const;

    void clear(); // effacer la pile lorsque l'on change de Level
};


#endif



/*
case Event::KeyPressed:
    if (event.key.code == Keyboard::Z) game.undo();
    if (event.key.code == Keyboard::Y) game.redo();
    break;

*/
