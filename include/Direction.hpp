#ifndef DIRECTION_HPP
#define DIRECTION_HPP
#include "Position.hpp"
enum class Direction{Haut,Bas,Gauche,Droite};
inline Position deplacement(Direction d)
{
   switch (d)
   {
   case Direction::Haut  : return Position{0,-1};
   case Direction::Bas   : return Position{0,1};
   case Direction::Droite: return Position{1,0};
   case Direction::Gauche: return Position{-1,0};
   } 
   return Position{0,0};
}

#endif