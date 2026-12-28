#ifndef PARSER_HPP
#define PARSER_HPP

#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Level.hpp"
#include "LevelBuilder.hpp"

class Parser {
    private:
        std::ifstream fichier;
        std::string nomFichier;
        int numLigne;
        int prochainId;
        LevelBuilder builder;

        bool lireLigne(std::string& ligne);          // saute les lignes vides
        std::runtime_error erreur(const std::string& message) const;

        void lireEntete();
        void lireMonde(int idParent);
        int creerMonde(int idParent, const std::vector<std::string>& grille);
        void placerSymbole(int idMonde, char symbole, const Position& pos);
        void ajouterCadre(int idMonde, int colonnes, int lignes);
        void lireBoite(int idMonde, const std::string& ligne);

        explicit Parser(const std::string& nomFichier);
        Level lire();

    public:
        static Level charger(const std::string& nomFichier);
};

#endif