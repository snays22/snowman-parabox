#ifndef CASE_HPP
#define CASE_HPP
#include "Types.hpp"

class Entite;
/* Une case est un sol + un pointeur de l'objet posé dessus */
class Case
{
    private:
        Sol sol;
        Entite* entite;

    public:
        Case();
        explicit Case(Sol); // a revoir ??
        Sol getSol() const;
        const Entite* getEntite() const;
        Entite* getEntite();
        void setSol(Sol );
        void setEntite(Entite*);
        bool estLibre() const;

};

#endif