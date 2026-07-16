#include "controller.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

Camera camera;

float speed = 5.0f;
float speedChangeRate = 2.0f;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float lastYawRecorded = camera.yaw;
glm::vec3 lastFrontRecorded = camera.FrontXZ();
glm::vec3 lastRightRecorded = camera.RightXZ();

void Controller::UpdateTime()
{
    float current = glfwGetTime();

    deltaTime = current - lastFrame;

    lastFrame = current;
}

void Controller::Update(GLFWwindow* window)
{
    float velocity = speed * deltaTime;

    // glm::vec3 front = camera.FrontXZ();
    // glm::vec3 right = camera.RightXZ();
    if (camera.yaw != lastYawRecorded)
    {
        lastFrontRecorded = camera.FrontXZ();
        lastRightRecorded = camera.RightXZ();
        lastYawRecorded = camera.yaw;
    }

    glm::vec3 movementDirection(0.0f, 0.0f, 0.0f);

    if (glfwGetKey(window, GLFW_KEY_W))
        movementDirection += lastFrontRecorded;

    if (glfwGetKey(window, GLFW_KEY_S))
        movementDirection -= lastFrontRecorded;

    if (glfwGetKey(window, GLFW_KEY_A))
        movementDirection -= lastRightRecorded;

    if (glfwGetKey(window, GLFW_KEY_D))
        movementDirection += lastRightRecorded;

    if (glm::length(movementDirection) > 0.0f) {
        movementDirection = glm::normalize(movementDirection);
        camera.position += movementDirection * velocity;
    }

    if (glfwGetKey(window, GLFW_KEY_UP))
        speed += speedChangeRate * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_DOWN))
        speed -= speedChangeRate * deltaTime;
}