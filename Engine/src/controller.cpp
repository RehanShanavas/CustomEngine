#include "controller.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

Camera camera;

float speed = 5.0f;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

void Controller::UpdateTime()
{
    float current = glfwGetTime();

    deltaTime = current - lastFrame;

    lastFrame = current;
}

void Controller::Update(GLFWwindow* window)
{
    float velocity = speed * deltaTime;

    glm::vec3 front = camera.Front();

    glm::vec3 right =
        glm::normalize(
            glm::cross(
                front,
                glm::vec3(0,1,0)
            )
        );

    if(glfwGetKey(window, GLFW_KEY_W))
        camera.position += front * velocity;

    if(glfwGetKey(window, GLFW_KEY_S))
        camera.position -= front * velocity;

    if(glfwGetKey(window, GLFW_KEY_A))
        camera.position -= right * velocity;

    if(glfwGetKey(window, GLFW_KEY_D))
        camera.position += right * velocity;

    if(glfwGetKey(window, GLFW_KEY_Q))
        camera.position.y -= velocity;

    if(glfwGetKey(window, GLFW_KEY_E))
        camera.position.y += velocity;

    float rotation = 60.0f * deltaTime;

    if(glfwGetKey(window, GLFW_KEY_LEFT))
        camera.yaw -= rotation;

    if(glfwGetKey(window, GLFW_KEY_RIGHT))
        camera.yaw += rotation;

    if(glfwGetKey(window, GLFW_KEY_UP))
        camera.pitch += rotation;

    if(glfwGetKey(window, GLFW_KEY_DOWN))
        camera.pitch -= rotation;

    if(camera.pitch > 89.0f)
        camera.pitch = 89.0f;

    if(camera.pitch < -89.0f)
        camera.pitch = -89.0f;
}