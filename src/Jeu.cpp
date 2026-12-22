#include "Jeu.hpp"
#include <stdexcept>

using namespace std;

Jeu::Jeu(const std::vector<std::string> &files)
: fichiers(files), indice(0), courant(nullptr)
{
    if(fichiers.empty()){
        throw invalid_argument("Jeu::Jeu(files) : Aucun fichier de niveau fourni");
    }

    chargerNiveau(0);
}

Jeu::~Jeu()
{
    delete courant;
}

const Level &Jeu::getLevel() const{
    if(courant == nullptr) 
        throw runtime_error("Jeu::getLevel : Le niveau courant n'est pas chargé");
    
    return *courant;
}

void Jeu::chargerNiveau(unsigned int id)
{
    if(id >= fichiers.size())
        throw out_of_range("Jeu::chargerNiveau : Indice de niveau invalide");
    
    Level * nouveau = parser.parser(fichiers[id]);

    if(nouveau == nullptr)
        throw runtime_error("Jeu::chargerNiveau : Impossible de charger le niveau");

    delete courant;
    courant = nouveau;
    indice = id;
}

void Jeu::niveauSuivant()
{
    if(indice + 1 < fichiers.size())
        chargerNiveau(indice + 1);
}

void Jeu::niveauPrecedent()
{
    if(indice -1 >= 0)
        chargerNiveau(indice -1);
}

void Jeu::undo()
{
}

void Jeu::redo()
{
}
