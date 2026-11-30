#ifndef ENTITE_HPP
#define ENTITE_HPP

#include <ostream>
#include "Types.hpp"
#include "Position.hpp"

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
    public:
        Boite(const Position &pos,int idMondeInterieur);
        Entite* clone() const override;
        int getIdMondeInterieur() const ;
        void afficher(std::ostream& out) const override;
        bool estEntrable() const  override ;
        
        
};

class BouleNeige : public Entite {
    private:
        TailleNeige taille;
    public:
        BouleNeige(const Position &p, TailleNeige taille);
        Entite* clone() const override;
        TailleNeige getTaille() const ;
        bool grossir();    // false si deja Grande
        bool diminuer();   // false si deja Petite
        void afficher(std::ostream& out) const override;
        bool estPoussable() const  override;
        bool estEntrable() const  override ;
        FormeObjet getForme() const override;
        bool absorberNeige() override;
        bool fondre() override;
        
};

#endif