#include "Historique.hpp"

void Historique::sauvegarder(const Level & l )
{
    undoStack.push(l);
    redoStack = std::stack<Level>(); 
    // un nouveau coup invalide le redo

}

bool Historique::undo(Level &courant)
{
    if(undoStack.empty()) return false;
    redoStack.push(courant) ;
    courant = undoStack.top();
    undoStack.pop();

    return true;
}

bool Historique::redo(Level &courant)
{
    if(redoStack.empty()) return false;
    undoStack.push(courant);
    courant = redoStack.top();
    redoStack.pop();

    return true;
}

bool Historique::peutUndo() const
{
    return !undoStack.empty();
}

bool Historique::peutRedo() const
{
    return !redoStack.empty();
}

void Historique::clear()
{
    undoStack = std::stack<Level>() ; 
    redoStack = std::stack<Level>();
}
