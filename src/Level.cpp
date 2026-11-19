#include "Level.hpp"
#include "Monde.hpp"

Level::Level() : prochainID(0), idCourant(0) {}

int Level::creerMonde(int c, int l){
    int id = prochainID;
    prochainID++;
    mondes[id] = new Monde(id, c, l);
    return id;
}


// pas fini