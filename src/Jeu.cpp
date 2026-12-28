#include "Jeu.hpp"
#include "Parser.hpp"
#include <stdexcept>

using namespace std;

Jeu::Jeu(const vector<string> &files)
    : fichiers(files), indice(0), courant(nullptr)
{
    if(fichiers.empty()){
        throw invalid_argument("Jeu::Jeu : Aucun fichier de niveau fourni");
    }

    chargerNiveau(0);
}

Jeu::~Jeu()
{
    delete courant;
}

Level &Jeu::getLevel() const
{
    if(courant == nullptr)
        throw runtime_error("Jeu::getLevel : Le niveau courant n'est pas chargé");

    return *courant;
}

bool Jeu::jouer(Direction d)
{
    Level avant{*courant};

    if(!courant->deplacerJoueur(d))
        return false;

    history.sauvegarder(avant);

    if(courant->estResolut()){
        niveauSuivant();
    }

    return true;
}

void Jeu::chargerNiveau(unsigned int id)
{
    if(id >= fichiers.size())
        throw out_of_range("Jeu::chargerNiveau : Indice de niveau invalide");

    Level nouveau = Parser::charger(fichiers[id]);

    delete courant;
    courant = new Level(nouveau);
    indice = id;
    history.clear();
}

bool Jeu::niveauPrecedent()
{
    if(indice == 0)
        return false;

    chargerNiveau(indice - 1);
    return true;
}

void Jeu::undo()
{
    if(courant != nullptr)
        history.undo(*courant);
}

void Jeu::redo()
{
    if(courant != nullptr)
        history.redo(*courant);
}

bool Jeu::niveauSuivant()
{
    if(indice + 1 >= fichiers.size())
        return false;

    chargerNiveau(indice + 1);
    return true;
}