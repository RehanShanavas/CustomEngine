#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "world.h"
#include "shader.h"

class Renderer
{
public:

    Renderer();

    void Initialize();

    void LoadWorld(
        const World& world
    );

    void Render(Shader& shader);

    void Cleanup();

private:

    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;

    unsigned int indexCount;

    glm::mat4 CreateModel();
    glm::mat4 CreateProjection(float aspect);

    void UploadMatrices(Shader& shader);
};