#ifndef MONDE_HPP
#define MONDE_HPP
#include<vector>
#include "Case.hpp"
#include "Position.hpp"
#include "Cible.hpp"
class Monde{
    private:
        const int idParent;
        const int id;
        int nbColonnes;
        int nbLignes;
        std::vector<std::vector<Case>> grille;
        std::vector<Cible> cibles;
        
        bool caseDisponible(Position) const;
        bool contient(const Position&) const;


    public:
        Monde(int idParent, int id, int nbColonnes, int nbLignes);       
        Monde( const Monde&);
        int getNBLignes() const;
        int getNBColonnes() const;
        int getId()  const;
        int getIdParent() const;
        Case& operator[](const Position& );
        const Case& operator[](const Position & ) const;

        ~Monde();

        void ajouteCible(const Cible&);
        void modifierSol(Position pos, Sol sol);
      
};


#endif 