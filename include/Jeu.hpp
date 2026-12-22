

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
    vector<string> fichiers;
    unsigned int indice;
    Historique history;
    Level *courant;

public:
    explicit Jeu(const std::vector<std::string>& fichiers);
    virtual ~Jeu();
    
    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;

    const Level& getLevel() const ;

    void chargerNiveau(unsigned int id);
    void niveauSuivant();
    void niveauPrecedent();

    void undo();
    void redo();

    /*void undo() {history.undo(level);}
    void redo() {history.redo(level);}*/

};




#endif