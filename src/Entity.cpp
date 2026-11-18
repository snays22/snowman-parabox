// entité = chose dans le jeu

#include "Entity.hpp"

static const char* kindName(EntityKind k) {
    switch (k) {
        case WALL:     return "Wall";
        case PLAYER:   return "Player";
        case BLOCK:    return "Block";
        case BOX:      return "Box";
        case SNOWBALL: return "Snowball";
    }
    return "?";
}

std::ostream& operator<<(std::ostream& out, const Entity& e){
    e.print(out); //liaison dynamique
    out << std::endl;
    return out;
}

void Entity::print(std::ostream& out) const {
    out << kindName(type) << " ("<<x 
    << "," << y << ") ," 
    << "poussable = " << pushable 
    << " , entrée = " << enterable ;

}


Entity::Entity(int x, int y, EntityKind type, bool push, bool enter)
: x(x), y(y), type(type), pushable(push), enterable(enter) {}
Entity::~Entity(){}
void Entity::setPosition(int nx, int ny) {
    x = nx;
    y = ny;
}

Wall::Wall(int x, int y): Entity(x,y,WALL,false,false) {}
// bool Wall::isEnterable() const {return false;}
// bool Wall::isPushable() const { return false;}
Entity* Wall::clone() const{
    return new Wall(*this);
}
// EntityKind Wall::kind() const{return WALL;}


Player::Player(int x, int y):Entity(x,y,PLAYER,false, false) {}
Entity* Player::clone() const {
    return new Player(*this);
}
// EntityKind Player::kind() const {return PLAYER;}
// bool Player::isEnterable() const {return false;}
// bool Player::isPushable() const {return false;}

Block::Block(int x, int y, EntityKind type, bool enter): Entity(x,y,BLOCK,true, enter) {}

Block::Block(int x, int y) : Entity(x, y, BLOCK, true, false) {}
Entity* Block::clone() const {
    return new Block(*this);
}

Box::Box(int x, int y, int world):Block(x,y, BOX, true), innerWorldId(world) {}
Entity* Box::clone() const {
    return new Box(*this);
}
void Box::print(std::ostream& out) const{
    Block::print(out);
    out << " , innerWorldID = " << innerWorldId ;
}

Snowball::Snowball(int x, int y, SnowSize s):Entity(x,y,SNOWBALL,true,false), size(s) {}
Entity* Snowball::clone() const {
    return new Snowball(*this);
}

bool Snowball::grow(){
    if(size == LARGE) return false;
    size = static_cast<SnowSize>(size+1);
    return true;
    
}

bool Snowball::shrink(){
    if(size == SMALL) return false;
    size = static_cast<SnowSize>(size-1);
    return true;

}


void Snowball::print(std::ostream& out) const {
    Entity::print(out);
    out << ", size = " << static_cast<int>(size);
}