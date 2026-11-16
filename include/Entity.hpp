#ifndef ENTITY_HPP
#define ENTITY_HPP

class Entity {
public:
    Entity();
    ~Entity();

    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;

private:
    int x;
    int y;
};

#endif // ENTITY_HPP
