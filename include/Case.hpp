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
        Case(const Case&); // copie profonde "clone()"
        Case& operator=(const Case&);
        virtual ~Case(); // gere la suppression d'entité (fuite memoire)

        Sol getSol() const;
        Entite* getEntite() const;
        void setSol(Sol );
        void setEntite(Entite*); // détruit l'ancienne
        bool estLibre() const;
        Entite* retirerEntite(); //rendre une case vide pour permettre le déplacment de l'entité

};

#endif