// entité = chose dans le jeu

#include "Entity.hpp"

Entity::Entity(int x, int y): x(x), y(y) {}
Entity::~Entity(){}
void Entity::setPosition(int nx, int ny) {
    x = nx;
    y = ny;
}

Wall::Wall(int x, int y): Entity(x,y) {}
bool Wall::isEnterable() const {return false;}
bool Wall::isPushable() const { return false;}
Entity* Wall::clone() const{
    return new Wall(*this);
}
EntityKind Wall::kind() const{return WALL;}


Player::Player(int x, int y):Entity(x,y) {}
Entity* Player::clone() const {
    return new Player(*this);
}
EntityKind Player::kind() const {return PLAYER;}
bool Player::isEnterable() const {return false;}
bool Player::isPushable() const {return false;}




