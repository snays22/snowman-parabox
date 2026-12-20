#ifndef ENTITE_HPP
#define ENTITE_HPP

#include <ostream>
#include<vector>
#include "Types.hpp"
#include "Position.hpp"
#include "Direction.hpp"
// classe abstraite

class Entite {
    private:
        Position pos;
       
    protected:
        Entite(const Position& p);

    public:
        virtual ~Entite();
        virtual Entite* clone() const = 0;
        virtual void afficher(std::ostream& out) const;
        virtual bool estPoussable() const = 0 ;
        virtual bool estEntrable() const = 0  ;
        virtual FormeObjet getForme() const = 0;
        void setPosition(const Position & p);
        Position getPosition() const ;
        virtual bool absorberNeige();
        virtual bool fondre();
        virtual bool accueillir(Entite & arrivant);
        virtual   bool estBonhomme() const;
        
        
};

std::ostream& operator<<(std::ostream& out, const Entite& e);

class Joueur : public Entite {
    public:
        Joueur(const Position& p);
        Entite* clone() const override;
        bool estPoussable() const  override;
        bool estEntrable() const  override ;
        FormeObjet getForme() const override;
};

class Bloc : public Entite {

    public:
        Bloc(const Position& p);
        Entite* clone() const override;
        bool estPoussable() const  override;
        bool estEntrable() const  override ;
        FormeObjet getForme() const override;
};
// une boite est un Bloc qui contient un monde interieur
class Boite : public Bloc {
    private:
        int idMondeInterieur;
        Direction ouverture;
    public:
        Boite(const Position &pos,int idMondeInterieur, Direction ouverture = Direction::Haut);
        Entite* clone() const override;

        int getIdMondeInterieur() const ;
        Direction getOuverture() const;

        void afficher(std::ostream& out) const override;
        bool estEntrable() const  override {return true;}
        bool estPoussable() const override {return false;}
        Position positionOuverture() const;
};

class BouleNeige : public Entite {
    private:
        std::vector<TailleNeige> pile; //pile[0] =la boule du bas
    public:
        BouleNeige(const Position &p, TailleNeige taille);
        Entite* clone() const override;

        bool grossir();    // false si deja Grande
        bool diminuer();   // false si deja Petite
        void afficher(std::ostream& out) const override;
        bool estPoussable() const  override;
        bool estEntrable() const  override ;
        FormeObjet getForme() const override;
        bool absorberNeige() override;
        bool fondre() override;

        TailleNeige getTailleHaut() const;
        bool estSeul()const;
        bool  estPlein() const;
        bool estBonhomme() const override;
        void empiler(TailleNeige taille );
        const std::vector<TailleNeige>& getPile() const;
        bool accueillir(Entite& arrivant) override;

        
};

#endif