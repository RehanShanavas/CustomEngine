#include <GL/glew.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <random>


#include "grass_renderer.h"
#include "../controller.h"

#include <glm/gtc/matrix_transform.hpp>

#include <cstddef>


static std::mt19937 rng(std::random_device{}());
static std::uniform_real_distribution<float> dist(0.0f, 1.0f);

static float RandomFloat(float min, float max)
{
    return min + (max - min) * dist(rng);
}

GrassRenderer::GrassRenderer()
{
    VAO = 0;
    VBO = 0;
    instanceVBO = 0;

    instanceCount = 0;
}



void GrassRenderer::Initialize()
{
    float h = RandomFloat(0.2f, 0.3f)/3.2f;

    float blade[] =
    {
        // Segment 0
        -0.05f, h*0, 0.0f,
        0.05f, h*0, 0.0f,
        0.045f,h*1, 0.0f,

        -0.05f, h*0, 0.0f,
        0.045f,h*1, 0.0f,
        -0.045f,h*1, 0.0f,


        // Segment 1
        -0.045f,h*1,0.0f,
        0.045f,h*1,0.0f,
        0.038f,h*2,0.0f,

        -0.045f,h*1,0.0f,
        0.038f,h*2,0.0f,
        -0.038f,h*2,0.0f,


        // Segment 2
        -0.038f,h*2,0.0f,
        0.038f,h*2,0.0f,
        0.030f,h*3,0.0f,

        -0.038f,h*2,0.0f,
        0.030f,h*3,0.0f,
        -0.030f,h*3,0.0f,


        // Segment 3
        -0.030f,h*3,0.0f,
        0.030f,h*3,0.0f,
        0.020f,h*4,0.0f,

        -0.030f,h*3,0.0f,
        0.020f,h*4,0.0f,
        -0.020f,h*4,0.0f,


        // Segment 4
        -0.020f,h*4,0.0f,
        0.020f,h*4,0.0f,
        0.012f,h*5,0.0f,

        -0.020f,h*4,0.0f,
        0.012f,h*5,0.0f,
        -0.012f,h*5,0.0f,


        // Segment 5 (tip)
        -0.012f,h*5,0.0f,
        0.012f,h*5,0.0f,
        0.000f,h*6,0.0f,

        -0.012f,h*5,0.0f,
        0.000f,h*6,0.0f,
        -0.010f,h*6,0.0f
    };


    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &instanceVBO);


    glBindVertexArray(VAO);



    // ====================
    // Blade mesh
    // ====================

    glBindBuffer(
        GL_ARRAY_BUFFER,
        VBO
    );


    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(blade),
        blade,
        GL_STATIC_DRAW
    );


    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );


    glEnableVertexAttribArray(0);



    // ====================
    // Instance buffer
    // ====================

    glBindBuffer(
        GL_ARRAY_BUFFER,
        instanceVBO
    );



    // Position

    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(GrassInstance),
        (void*)offsetof(GrassInstance, position)
    );

    glEnableVertexAttribArray(1);

    glVertexAttribDivisor(
        1,
        1
    );



    // Rotation

    glVertexAttribPointer(
        2,
        1,
        GL_FLOAT,
        GL_FALSE,
        sizeof(GrassInstance),
        (void*)offsetof(GrassInstance, rotation)
    );

    glEnableVertexAttribArray(2);

    glVertexAttribDivisor(
        2,
        1
    );



    // Scale

    glVertexAttribPointer(
        3,
        1,
        GL_FLOAT,
        GL_FALSE,
        sizeof(GrassInstance),
        (void*)offsetof(GrassInstance, scale)
    );

    glEnableVertexAttribArray(3);

    glVertexAttribDivisor(
        3,
        1
    );



    // Color

    glVertexAttribPointer(
        4,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(GrassInstance),
        (void*)offsetof(GrassInstance, color)
    );

    glEnableVertexAttribArray(4);

    glVertexAttribDivisor(
        4,
        1
    );



    // // Wind direction

    // glVertexAttribPointer(
    //     5,
    //     2,
    //     GL_FLOAT,
    //     GL_FALSE,
    //     sizeof(GrassInstance),
    //     (void*)offsetof(GrassInstance, windOffset)
    // );

    // glEnableVertexAttribArray(5);

    // glVertexAttribDivisor(
    //     5,
    //     1
    // );



    // // Wind strength

    // glVertexAttribPointer(
    //     6,
    //     1,
    //     GL_FLOAT,
    //     GL_FALSE,
    //     sizeof(GrassInstance),
    //     (void*)offsetof(GrassInstance, windStrength)
    // );

    // glEnableVertexAttribArray(6);

    // glVertexAttribDivisor(
    //     6,
    //     1
    // );



    // glBindVertexArray(0);
}





void GrassRenderer::LoadInstances(
    const std::vector<GrassInstance>& newInstances
)
{
    instances = newInstances;


    instanceCount =
        static_cast<unsigned int>(
            instances.size()
        );


    glBindVertexArray(VAO);


    glBindBuffer(
        GL_ARRAY_BUFFER,
        instanceVBO
    );


    glBufferData(
        GL_ARRAY_BUFFER,
        instances.size() * sizeof(GrassInstance),
        instances.data(),
        GL_DYNAMIC_DRAW
    );


    glBindVertexArray(0);
}





void GrassRenderer::UploadMatrices(
    Shader& shader
)
{
    glm::mat4 view =
        camera.View();


    int width;
    int height;


    glfwGetFramebufferSize(
        glfwGetCurrentContext(),
        &width,
        &height
    );


    float aspect =
        (float)width /
        (float)height;


    float size =
        camera.zoom;


    glm::mat4 projection =
        glm::ortho(
            -size * aspect,
             size * aspect,
            -size,
             size,
            0.1f,
            100.0f
        );



    glUniformMatrix4fv(
        glGetUniformLocation(
            shader.ID,
            "view"
        ),
        1,
        GL_FALSE,
        &view[0][0]
    );


    glUniformMatrix4fv(
        glGetUniformLocation(
            shader.ID,
            "projection"
        ),
        1,
        GL_FALSE,
        &projection[0][0]
    );
}





void GrassRenderer::Render(
    Shader& shader
)
{
    if(instanceCount == 0)
        return;


    shader.use();



    glUniform1f(
        glGetUniformLocation(
            shader.ID,
            "time"
        ),
        glfwGetTime()
    );



    UploadMatrices(shader);



    glBindVertexArray(VAO);



    glDrawArraysInstanced(
        GL_TRIANGLES,
        0,
        36,
        instanceCount
    );



    glBindVertexArray(0);
}





void GrassRenderer::Cleanup()
{
    glDeleteVertexArrays(
        1,
        &VAO
    );


    glDeleteBuffers(
        1,
        &VBO
    );


    glDeleteBuffers(
        1,
        &instanceVBO
    );


    VAO = 0;
    VBO = 0;
    instanceVBO = 0;
}