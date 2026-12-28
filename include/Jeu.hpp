

#ifndef JEU_HPP
#define JEU_HPP

#include <vector>
#include <string>

#include "Historique.hpp"
#include "Level.hpp"
#include "Parser.hpp"

class Jeu
{
private:
    Parser parser;
    std::vector<std::string> fichiers;
    unsigned int indice;
    Historique history;
    Level *courant;

public:
    explicit Jeu(const std::vector<std::string>& fichiers);
    virtual ~Jeu();
    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;
    virtual ~Jeu();

    void chargerNiveau(unsigned int id);
    void niveauSuivant();
    void niveauPrecedent();
    
    bool jouer(Direction d);
    void undo();
    void redo();

};




#endif