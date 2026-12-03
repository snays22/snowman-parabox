#include "LevelBuilder.hpp"
#include "Level.hpp"


Level LevelBuilder::build(){
    Level niveau(idCourant, mondes);
    return niveau;
}

