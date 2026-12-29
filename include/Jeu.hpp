#ifndef JEU_HPP
#define JEU_HPP

#include <vector>
#include <string>

#include "Historique.hpp"
#include "Level.hpp"

class Jeu
{
private:
    std::vector<std::string> fichiers;
    unsigned int indice;
    Level *courant;
    Historique history;

public:
    explicit Jeu(const std::vector<std::string>& fichiers);
    ~Jeu();


    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;

    void chargerNiveau(unsigned int id);
    bool niveauSuivant();
    bool niveauPrecedent();

    bool jouer(Direction d);
    void undo();
    void redo();
    void rejouer();
    Level& getLevel() const;

    unsigned int getIndiceNiveau() const;
    unsigned int getNombreNiveaux() const;
};

#endif