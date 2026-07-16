#pragma once

#include <glm/glm.hpp>


struct GrassInstance
{
    glm::vec3 position;

    float rotation;

    float scale;

    glm::vec3 color;


    glm::vec2 windOffset;

    float windStrength;
};