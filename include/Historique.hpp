#ifndef HISTORIQUE_HPP
#define HISTORIQUE_HPP

#include <vector>

class Level;

class Historique {
    private :
        std::vector<Level> undoStack; // ctrl + Z état pour revenir en arrière
        std::vector<Level> redoStack; // ctrl + Y (etat que l'on avait annulé mais qu'on rejoue)

    public : 
    Historique() = default;
    Historique(const Historique&) = delete;
    Historique& operator=(const Historique&) = delete;

    void sauvegarder(const Level&); //méthode à appeler avant un coup
    bool undo(Level& courant);
    bool redo(Level& courant);

    void clear(); // effacer la pile lorsque l'on change de Level
};


#endif



/*
case Event::KeyPressed:
    if (event.key.code == Keyboard::Z) game.undo();
    if (event.key.code == Keyboard::Y) game.redo();
    break;

*/
