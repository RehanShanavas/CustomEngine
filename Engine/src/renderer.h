#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "shader.h"

class Renderer
{
public:

    Renderer();

    void Initialize();

    void Render(Shader& shader);

    void Cleanup();

private:

    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;

    glm::mat4 CreateModel();
    glm::mat4 CreateProjection(float aspect);

    void UploadMatrices(Shader& shader);
};