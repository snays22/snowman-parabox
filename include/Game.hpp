/*
case Event::KeyPressed:
    if (event.key.code == Keyboard::Z) game.undo();
    if (event.key.code == Keyboard::Y) game.redo();
    break;

*/


#ifndef GAME_HPP
#define GAME_HPP

#include "Historique.hpp"

class Level;

class Game
{
private:
    Historique history;
    Level level;
public:
    Game(/* args */);
    ~Game();

    void undo() {history.undo(level);}
    void redo() {history.redo(level);}
};




#endif