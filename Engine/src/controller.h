#pragma once

#include <GLFW/glfw3.h>

#include "camera.h"

// Global camera used by the renderer
extern Camera camera;

// Frame timing
extern float deltaTime;

namespace Controller
{
    void UpdateTime();

    void Update(GLFWwindow* window);
}