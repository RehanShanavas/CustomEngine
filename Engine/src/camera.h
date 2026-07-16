#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


class Camera
{

public:

    glm::vec3 position;

    float yaw;
    float pitch;


    Camera()
    {
        position =
        {
            10.0f,
            10.0f,
            10.0f
        };

        yaw = -135.0f;
        pitch = -35.264f;
    }



    glm::vec3 Front()
    {

        glm::vec3 direction;

        direction.x =
            cos(glm::radians(yaw))
            *
            cos(glm::radians(pitch));


        direction.y =
            sin(glm::radians(pitch));


        direction.z =
            sin(glm::radians(yaw))
            *
            cos(glm::radians(pitch));


        return glm::normalize(direction);
    }



    glm::mat4 View()
    {

        return glm::lookAt(
            position,
            position + Front(),
            glm::vec3(0,1,0)
        );

    }

};