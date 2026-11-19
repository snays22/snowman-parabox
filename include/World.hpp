#pragma once

#include "Target.hpp"
#include "Entity.hpp"

#include <vector>

class World {
private:
    int id, parentID, width, height;
    std::vector<Entity*> entities;
    std::vector<Target> targets;
};