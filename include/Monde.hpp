#ifndef MONDE_HPP
#define MONDE_HPP
#include<vector>
#include "Case.hpp"
#include "Position.hpp"
class Monde{
    private:
        const int idParent;
        const int id;
        int nbColonnes;
        int nbLignes;
        std::vector<std::vector<Case>> grille;

    public:
        Monde(int idParent, int id, int nbColonnes, int nbLignes);       
        int getNBLignes() const;
        int getNBColonnes() const;
        int getId()  const;
        int getIdParent() const;
        Case& operator[](const Position& );
        const Case& operator[](const Position & ) const;
        bool contient(const Position&) const;

        ~Monde();

};


#endif 