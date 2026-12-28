#ifndef POSITION_HPP
#define POSITION_HPP
struct Position {
    int x;
    int y;

    bool operator==(const Position& autre) const
    {
        return (autre.x == x && autre.y == y);
        
    }
    Position operator+(const Position& autre) const
    {
        return Position{x+autre.x, y+autre.y};
    }
    Position operator-(const Position& autre) const
    {
        return Position{x - autre.x, y - autre.y};
    }
};


#endif