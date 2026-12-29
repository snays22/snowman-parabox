#ifndef MONDE_HPP
#define MONDE_HPP
#include<vector>
#include "Direction.hpp"
#include "Case.hpp"
#include "Position.hpp"
#include "Cible.hpp"
#include "Entite.hpp"
#include "Types.hpp"

const int AUCUN_PARENT = -1;

class Monde{
    friend class Level;

    private:
        const int id;
        const int idParent;
        const int nbColonnes;
        const int nbLignes;
        std::vector<std::vector<Case>> grille;
        std::vector<Cible> cibles; // les cibles du monde

        bool caseDisponible(const Position& pos) const;

       Position positionEntree() const ; //porte par laquelle on arrive en allant dans la direction d
    public:
        Monde( int id,int idParent, int nbColonnes, int nbLignes); 
        Monde(const Monde&) = default;
        Monde& operator=(const Monde&)=delete;  
        ~Monde() = default;


        /**Ajoute entite dans entities et le pose sur la case de sa position;e->
         * à partir de là, le monde en est proprietaire*/  
        void ajouterEntite(Entite *entite);   
        /* on deplace l'objet, et on met à jour sa position*/
        // void deplacerEntite(const Position& depart, const Position& arrivee );
        void supprimerEntite(const Position& p);
        void ajouterCible(const Cible& );
        void modifierSol(Position pos, Sol sol);

        const std::vector<Cible>& getCibles() const;
        std::vector<Entite*> getEntites() const;
        Entite* getJoueur() const;
        bool estMondePrincipal() const;
        int getNBLignes() const;
        int getNBColonnes() const;
        int getId()  const;
        int getIdParent() const;

        Case& operator[](const Position& );
        const Case& operator[](const Position & ) const;
        bool contient(const Position&) const;

        // bool deplacerJoueur(Direction d);
        // bool pousserObjet(const Position &p, Direction d);
        void deplacerEntite(const Position& depart, const Position & arrivee);
};


#endif 