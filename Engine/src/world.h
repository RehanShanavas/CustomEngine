#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "worldgen/grass.h"


struct Vertex
{
    glm::vec3 position;
    glm::vec3 color;
};


class World
{
public:

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<GrassInstance> grassInstances;

};