#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


class Camera
{

public:

    glm::vec3 position;

    float yaw;
    float pitch;

    float zoom = 10.0f;

    float camera_distance = 10.0f;

    Camera()
    {
        position =
        {
            camera_distance,
            camera_distance,
            camera_distance
        };

        yaw = -135.0f;
        pitch = -45.0f;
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

    glm::vec3 FrontXZ()
    {
        glm::vec3 direction;

        direction.x = cos(glm::radians(yaw));
        direction.y = 0;
        direction.z = sin(glm::radians(yaw));

        return glm::normalize(direction);
    }

    glm::vec3 RightXZ()
    {
        return glm::normalize(glm::cross(FrontXZ(), glm::vec3(0,1,0)));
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