#pragma once

#include <iostream>
#include "Types.hpp"

// class abstract
class Entity {
    private :
        int x, y;
        EntityKind type;
        bool pushable;
        bool enterable;

    protected :
        Entity(int x, int y, EntityKind type, bool push, bool enter);

    public :
        virtual ~Entity();
        // méthode virtuelle pure , oblige la redéfintion dans les class Filles
        virtual Entity* clone() const = 0;
        virtual void print(std::ostream& out) const ;
        
        EntityKind kind() const { return type; }

        int getX() const {return x;}
        int getY() const {return y;}
        bool isPushable() const {return pushable;}
        bool isEnterable() const {return enterable;}
        void setPosition(int, int);
    
};

std::ostream& operator<<(std::ostream& out, const Entity& e);

class Wall : public Entity {
    public:
        Wall(int x, int y);
        Entity* clone() const override;


};


class Block : public Entity{
    protected :
    Block(int x, int y, EntityKind type, bool enter); // pour les classes Filles, un block est toujours poussable
    public:
    Block(int x, int y);
    Entity* clone() const override;
  
};

class Box : public Block {
    private:
        int innerWorldId;
    public:
        Box(int x, int y, int innerWorldId);
        Entity* clone() const override;
        int getInnerWorldId() const { return innerWorldId; }

        void print(std::ostream &out) const override;
};

class Player : public Entity {
    public :
        Player(int x, int y);
        Entity* clone() const override;    
};

class Snowball : public Entity {
    private :
        SnowSize size;
    public :
        Snowball(int x, int y, SnowSize size);
        Entity* clone() const override;        
        SnowSize getSize() const { return size;}
        bool grow(); // leve une erreur si deja LARGE
        bool shrink(); // leve une erreur si deja SMALL

        void print(std::ostream &out) const override;
};