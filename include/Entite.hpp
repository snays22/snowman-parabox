#ifndef ENTITE_HPP
#define ENTITE_HPP

#include <ostream>
#include "Types.hpp"
#include "Position.hpp"

// classe abstraite
class Entite {
    private:
        Position pos;
        TypeEntite type;
        bool poussable;
        bool entrable;

    protected:
        Entite(Position p, TypeEntite type, bool poussable, bool entrable);

    public:
        virtual ~Entite();
        virtual Entite* clone() const = 0;
        virtual void afficher(std::ostream& out) const;

        TypeEntite getType() const { return type; }
        Position getPosition() const {return pos;}
        
        bool estPoussable() const { return poussable; }
        bool estEntrable() const { return entrable; }
        void setPosition(int nx, int ny);
};

std::ostream& operator<<(std::ostream& out, const Entite& e);

class Joueur : public Entite {
    public:
        Joueur(Position p);
        Entite* clone() const override;
};

class Bloc : public Entite {
    protected:
        // pour les classes filles : un bloc est toujours poussable
        Bloc(Position p, TypeEntite type, bool entrable);
    public:
        Bloc(Position p);
        Entite* clone() const override;
};

class Boite : public Bloc {
    private:
        int idMondeInterieur;
    public:
        Boite(Position pos,int idMondeInterieur);
        Entite* clone() const override;
        int getIdMondeInterieur() const { return idMondeInterieur; }
        void afficher(std::ostream& out) const override;
};

class BouleNeige : public Entite {
    private:
        TailleNeige taille;
    public:
        BouleNeige(Position p, TailleNeige taille);
        Entite* clone() const override;
        TailleNeige getTaille() const { return taille; }
        bool grossir();    // false si deja Grande
        bool diminuer();   // false si deja Petite
        void afficher(std::ostream& out) const override;
};

#endif