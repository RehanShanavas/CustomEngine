#include "renderer.h"
#include "controller.h"

#include <GLFW/glfw3.h>


Renderer::Renderer()
{
    VAO = 0;
    VBO = 0;
    EBO = 0;

    indexCount = 0;
}


void Renderer::Initialize()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
}


void Renderer::LoadWorld(const World& world)
{
    indexCount = world.indices.size();


    glBindVertexArray(VAO);


    glBindBuffer(
        GL_ARRAY_BUFFER,
        VBO
    );

    glBufferData(
        GL_ARRAY_BUFFER,
        world.vertices.size() * sizeof(Vertex),
        world.vertices.data(),
        GL_STATIC_DRAW
    );


    glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        EBO
    );

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        world.indices.size() * sizeof(unsigned int),
        world.indices.data(),
        GL_STATIC_DRAW
    );


    // position attribute

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)0
    );

    glEnableVertexAttribArray(0);



    // color attribute

    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex,color)
    );

    glEnableVertexAttribArray(1);


    glBindVertexArray(0);
}



glm::mat4 Renderer::CreateModel()
{
    glm::mat4 model(1.0f);

    return model;
}



glm::mat4 Renderer::CreateProjection(float aspect)
{
    float size = camera.zoom;

    return glm::ortho(
        -size * aspect,
         size * aspect,
        -size,
         size,
        0.1f,
        100.0f
    );
}



void Renderer::UploadMatrices(Shader& shader)
{
    glm::mat4 model = CreateModel();
    glm::mat4 view = camera.View();


    int width;
    int height;

    glfwGetFramebufferSize(
        glfwGetCurrentContext(),
        &width,
        &height
    );


    float aspect =
        (float)width / height;


    glm::mat4 projection =
        CreateProjection(aspect);



    glUniformMatrix4fv(
        glGetUniformLocation(shader.ID,"model"),
        1,
        GL_FALSE,
        &model[0][0]
    );


    glUniformMatrix4fv(
        glGetUniformLocation(shader.ID,"view"),
        1,
        GL_FALSE,
        &view[0][0]
    );


    glUniformMatrix4fv(
        glGetUniformLocation(shader.ID,"projection"),
        1,
        GL_FALSE,
        &projection[0][0]
    );
}



void Renderer::Render(Shader& shader)
{

    glClearColor(
        0.1f,
        0.1f,
        0.15f,
        1.0f
    );


    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );


    shader.use();


    UploadMatrices(shader);


    glBindVertexArray(VAO);


    glDrawElements(
        GL_TRIANGLES,
        indexCount,
        GL_UNSIGNED_INT,
        0
    );


}



void Renderer::Cleanup()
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
        &EBO
    );
}