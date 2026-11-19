#include "Case.hpp"
#include <iostream>
using namespace std;

    Case::Case(): sol{Sol::Vide}, entite{nullptr} {}

    Case::Case(Sol s) : sol{s}, entite{nullptr} {}
    Sol Case::getSol() const
    {
            return sol;
    }
    Entite* Case::getEntite() const
    {
        return entite;
    }

    Entite *Case::getEntite()
    {
        return nullptr;
    }

    void Case::setSol(Sol autre)
    {
        sol=autre;
    }
    void Case::setEntite(Entite* autre)
    {
        entite=autre;
    }
    bool Case::estLibre() const
    {
            return  sol != Sol::Mur && entite == nullptr;
    }