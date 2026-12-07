#include "Case.hpp"
#include "Entite.hpp"

#include <iostream>
using namespace std;

    Case::Case(): sol{Sol::Vide}, entite{nullptr} {}

    Case::Case(Sol s) : sol{s}, entite{nullptr} {} // pour un Mur

    Case::Case(const Case & autre) 
    : sol{autre.sol}, entite{autre.entite ? autre.entite->clone() : nullptr} {}

    Case &Case::operator=(const Case &autre) {
        if( this == &autre) return *this;
        Entite *copie = autre.entite ? autre.entite->clone() : nullptr;
        delete entite;
        entite = copie;
        sol = autre.sol;
        return *this;    
    }

    Case::~Case(){
        delete entite;
    }

    Sol Case::getSol() const
    {
            return sol;
    }
    Entite* Case::getEntite() const
    {
        return entite;
    }

    void Case::setSol(Sol autre)
    {
        sol=autre;
    }
    void Case::setEntite(Entite* autre)
    {
        if (!estLibre()) return;
        if(autre == entite ) return;
        delete entite;
        entite=autre;
    }
    bool Case::estLibre() const
    {
            return  sol != Sol::Mur && entite == nullptr;
    }

    Entite *Case::retirerEntite()
    {
        Entite *e = entite;
        entite = nullptr;
        return e;
    }
