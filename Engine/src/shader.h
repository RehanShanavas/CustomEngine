#pragma once

#include <GL/glew.h>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader
{
public:

    unsigned int ID;

    Shader(const char* vertexPath,
           const char* fragmentPath)
    {
        std::string vertexCode;
        std::string fragmentCode;

        std::ifstream vFile(vertexPath);
        std::ifstream fFile(fragmentPath);

        std::stringstream vStream;
        std::stringstream fStream;

        vStream << vFile.rdbuf();
        fStream << fFile.rdbuf();

        vertexCode = vStream.str();
        fragmentCode = fStream.str();


        const char* vShaderCode = vertexCode.c_str();
        const char* fShaderCode = fragmentCode.c_str();


        unsigned int vertex;
        vertex = glCreateShader(GL_VERTEX_SHADER);

        glShaderSource(
            vertex,
            1,
            &vShaderCode,
            nullptr
        );

        glCompileShader(vertex);



        unsigned int fragment;

        fragment = glCreateShader(
            GL_FRAGMENT_SHADER
        );

        glShaderSource(
            fragment,
            1,
            &fShaderCode,
            nullptr
        );

        glCompileShader(fragment);



        ID = glCreateProgram();

        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);

        glLinkProgram(ID);


        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }


    void use()
    {
        glUseProgram(ID);
    }
};