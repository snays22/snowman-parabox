#include "Jeu.hpp"
#include <stdexcept>

using namespace std;

Jeu::Jeu(){

}

Jeu::~Jeu(){
    delete courant;
}

bool Jeu::jouer(Direction d)
{
    Level avant{*courant};
    if(!courant->deplacerJoueur(d)) return false;
    history.sauvegarder(avant);
    if (courant->estResolut()){
        niveauSuivant();
    }
    
    return true;
}

void Jeu::undo(){
    return history.undo(*courant);
}

void Jeu::redo(){
    return history.redo(*courant);
}

bool Jeu::niveauSuivant(){
    if(indice + 1 >= fichiers.size()) return false;
    ++indice;
    *courant = parser.charger(fichiers[indice]);
    history.clear();

    return true;
}
