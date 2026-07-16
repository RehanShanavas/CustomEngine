#pragma once

#include <GL/glew.h>

#include <vector>

#include <glm/glm.hpp>

#include "grass.h"
#include "../shader.h"


class GrassRenderer
{
private:

    unsigned int VAO;
    unsigned int VBO;
    unsigned int instanceVBO;

    unsigned int instanceCount;

    std::vector<GrassInstance> instances;


    void UploadMatrices(
        Shader& shader
    );


public:

    GrassRenderer();


    void Initialize();


    void LoadInstances(
        const std::vector<GrassInstance>& newInstances
    );


    void Render(
        Shader& shader
    );


    void Cleanup();

};