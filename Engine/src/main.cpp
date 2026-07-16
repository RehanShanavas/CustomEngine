#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>

#include "shader.h"
#include "renderer.h"
#include "controller.h"

bool InitializeOpenGL(GLFWwindow*& window)
{
    if (!glfwInit())
    {
        std::cout << "Failed to initialize GLFW\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    window = glfwCreateWindow(
        800,
        600,
        "Cube Engine",
        nullptr,
        nullptr
    );

    if (!window)
    {
        std::cout << "Failed to create window\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW\n";
        glfwTerminate();
        return false;
    }

    glEnable(GL_DEPTH_TEST);

    return true;
}

int main()
{
    GLFWwindow* window = nullptr;

    if (!InitializeOpenGL(window))
        return -1;

    Renderer renderer;
    renderer.Initialize();

    Shader shader(
        "Engine/shaders/vertex.glsl",
        "Engine/shaders/fragment.glsl"
    );

    while (!glfwWindowShouldClose(window))
    {
        Controller::UpdateTime();

        Controller::Update(window);

        renderer.Render(shader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    renderer.Cleanup();

    glfwTerminate();

    return 0;
}