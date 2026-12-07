#ifndef PASSAGE_HPP
#define PASSAGE_HPP

#include "Position.hpp"

struct Passage // retiens le chemin par lequel nous sommes passés
{
    int idMondeParent;
    Position positionBoite;
};

#endif // PASSAGE_HPP
