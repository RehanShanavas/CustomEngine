#include "color_utils.h"

#include <glm/glm.hpp>

namespace ColorUtils
{

    float waterThreshold = 0.225f;

    glm::vec3 TerrainColor(float value)
    {
        value = glm::clamp(value, 0.0f, 1.0f);
        float randomvalue = glm::fract(value * 100.0f); // Generate a pseudo-random value based on the input value

        // Water
        if (value < waterThreshold)
        {
            glm::vec3 deepBlue(0.0f, 0.1f, 0.6f);
            glm::vec3 shallowBlue(0.2f, 0.6f, 1.0f);

            float t = value / waterThreshold;

            return glm::mix(deepBlue, shallowBlue, t);
        }

        // Grass
        glm::vec3 darkGreen(0.2f, 0.6f, 0.4f);
        glm::vec3 lightGreen(0.2f, 0.9f, 0.4f);

        float t = randomvalue/2; // Use the pseudo-random value for interpolation

        return glm::mix(darkGreen, lightGreen, t);
    }
}