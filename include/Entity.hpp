#pragma once

#include "Type.hpp"

// class abstract
class Entity {
    protected :
        int x, y;
    public :
        Entity(int x, int y);
        virtual ~Entity();

        // méthode virtuelle pure , oblige la redéfintion dans les class Filles
        virtual bool isPushable() const = 0;
        virtual bool isEnterable() const = 0;
        virtual Entity* clone() const = 0;
        virtual EntityKind kind() const = 0;

        int getX() const {return x;}
        int getY() const {return y;}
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