#ifndef POSITION_HPP
#define POSITION_HPP
struct Position {
    int x;
    int y;

    bool operator==(const Position& autre) const
    {
        return (autre.x == x && autre.y == y);
        
    }
};


#endif