#include "wind.h"

#include "../utils/noise.h"

#include <glm/glm.hpp>

#include <cmath>


namespace Wind
{


float Map(float x, float z)
{
    return Noise::Perlin(
        x * 0.03f,
        z * 0.03f
    );
}



glm::vec2 Direction(float x,float z)
{
    glm::vec2 direction =
    {
        1.0f,   // X wind
        -1.0f   // Z wind
    };

    return glm::normalize(direction);
}


}