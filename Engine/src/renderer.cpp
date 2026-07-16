#include "renderer.h"
#include "controller.h"
#include <GLFW/glfw3.h>

Renderer::Renderer()
{
    VAO = 0;
    VBO = 0;
    EBO = 0;
}

float vertices[] =
{
    -1,-1,-1,
     1,-1,-1,
     1, 1,-1,
    -1, 1,-1,

    -1,-1, 1,
     1,-1, 1,
     1, 1, 1,
    -1, 1, 1
};

unsigned int indices[] =
{
    0,1,2,
    2,3,0,

    4,5,6,
    6,7,4,

    0,4,7,
    7,3,0,

    1,5,6,
    6,2,1,

    3,2,6,
    6,7,3,

    0,1,5,
    5,4,0
};

void Renderer::Initialize()
{
    glGenVertexArrays(1,&VAO);
    glGenBuffers(1,&VBO);
    glGenBuffers(1,&EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER,VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        EBO
    );

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        sizeof(indices),
        indices,
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3*sizeof(float),
        0
    );

    glEnableVertexAttribArray(0);
}

glm::mat4 Renderer::CreateModel()
{
    glm::mat4 model(1.0f);

    model = glm::scale(
        model,
        glm::vec3(1.0f,1.0f,1.0f)
    );

    return model;
}

glm::mat4 Renderer::CreateProjection(float aspect)
{
    float size = 10.0f;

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
    // glm::mat4 projection = CreateProjection();

    int width, height;
    glfwGetFramebufferSize(
        glfwGetCurrentContext(),
        &width,
        &height
    );
    float aspect = (float)width / height;
    glm::mat4 projection = CreateProjection(aspect);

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
        36,
        GL_UNSIGNED_INT,
        0
    );
}

void Renderer::Cleanup()
{
    glDeleteVertexArrays(1,&VAO);
    glDeleteBuffers(1,&VBO);
    glDeleteBuffers(1,&EBO);
}