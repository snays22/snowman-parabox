#ifndef MONDE_HPP
#define MONDE_HPP
#include<vector>
#include "Direction.hpp"
#include "Case.hpp"
#include "Position.hpp"
#include "Cible.hpp"
#include "Entite.hpp"
const int AUCUN_PARENT = -1;

class Monde{
    private:
    
        const int id;
        const int idParent;
        const int nbColonnes;
        const int nbLignes;
        std::vector<std::vector<Case>> grille;
        std::vector<Entite*> entites;// les objets dont le monde est propriétaire
        std::vector<Cible> cibles; // les cibles du monde

    public:
        Monde( int id,int idParent, int nbColonnes, int nbLignes); 
        ~Monde();
        Monde(const Monde&);
        Monde& operator=(const Monde&)=delete;  

        /**Ajoute entite dans entities et le pose sur la case de sa position;e->
         * à partir de là, le monde en est proprietaire*/  
        void ajouterEntite(Entite *entite);   
        /* on deplace l'objet, et on met à jour sa position*/
        void deplacerEntite(const Position& depart, const Position& arrivee );
        void ajouterCible(const Cible& );
        const std::vector<Cible>& getCibles() const;
        const std::vector<Entite*>& getEntites()const;
        bool estMondePrincipal() const;
        int getNBLignes() const;
        int getNBColonnes() const;
        int getId()  const;
        int getIdParent() const;
        Case& operator[](const Position& );
        const Case& operator[](const Position & ) const;

        void modifierSol(Position pos, Sol sol);
        bool contient(const Position&) const;
        Entite* getJoueur()const;
        bool deplacerJoueur(Direction d);
        bool pousserObjet(const Position &p, Direction d);
        void supprimerEntite(const Position& p);
        bool estResolu() const;


      
};


#endif 