#pragma once

#include "Type.hpp"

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

        int getX() const {return x;}
        int getY() const {return y;}
        bool isPushable() const {return pushable;}
        bool isEnterable() const {return enterable;}
        void setPosition(int, int);

};


class Wall : public Entity {
    public:
        Wall(int x, int y);

        bool isPushable() const override;
        bool isEnterable() const override;
        Entity* clone() const override;
        EntityKind kind() const override;

};


class Block : public Entity{
    public:
    Block(int x, int y);
    
    bool isPushable() const override;
    bool isEnterable() const override;
    Entity* clone() const override;
    EntityKind kind() const override;
    
};

class Box : public Block {
    private:
        int innerWorldId;
    public:
        Box(int x, int y, int innerWorldId);
        Entity* clone() const override;
        EntityKind kind() const override;
        bool isEnterable() const override;
        int getInnerWorldId() const { return innerWorldId; }

};

class Player : public Entity {
    public :
        Player(int x, int y);
        bool isPushable() const override;
        bool isEnterable() const override;
        Entity* clone() const override;
        EntityKind kind() const override;
    
};

class Snowball : public Entity {
    private :
        SnowSize size;
    public :
        Snowball(int x, int y, SnowSize size);
        bool isPushable() const override;
        bool isEnterable() const override;
        Entity* clone() const override;
        EntityKind kind() const override;
        
        SnowSize getSize() const { return size;}
        void grow(); // leve une erreur si deja LARGE
        void shrink(); // leve une erreur si deja SMALL

};