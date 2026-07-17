#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>

#include "shader.h"
#include "renderer.h"
#include "controller.h"
#include "world_generator.h"
#include "worldgen/grass_renderer.h"

void framebuffer_size_callback(
    GLFWwindow* window,
    int width,
    int height
)
{
    glViewport(0, 0, width, height);
}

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
    glfwWindowHint(GLFW_SAMPLES, 4);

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

    glfwSetFramebufferSizeCallback(
        window,
        framebuffer_size_callback
    );

    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW\n";
        glfwTerminate();
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    return true;
}

int main()
{
    GLFWwindow* window = nullptr;

    if (!InitializeOpenGL(window))
        return -1;

    Renderer renderer;
    renderer.Initialize();

    GrassRenderer grassRenderer;
    grassRenderer.Initialize();

    World world = WorldGenerator::GenerateGrid(30, 30);
    renderer.LoadWorld(world);

    grassRenderer.LoadInstances(world.grassInstances);

    Shader shader(
        "Engine/shaders/vertex.glsl",
        "Engine/shaders/fragment.glsl"
    );

    Shader grassShader(
        "Engine/shaders/grass_vertex.glsl",
        "Engine/shaders/grass_fragment.glsl"
    );

    while (!glfwWindowShouldClose(window))
    {
        Controller::UpdateTime();
        Controller::Update(window);

        renderer.Render(shader);

        grassRenderer.Render(grassShader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    renderer.Cleanup();
    grassRenderer.Cleanup();
    glfwTerminate();

    return 0;
}