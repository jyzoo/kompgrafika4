#include "shader.h"

#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const char* vertexPath,
               const char* fragmentPath)
{
    std::ifstream vFile(vertexPath);
    std::ifstream fFile(fragmentPath);

    std::stringstream vStream;
    std::stringstream fStream;

    vStream << vFile.rdbuf();
    fStream << fFile.rdbuf();

    std::string vString = vStream.str();
    std::string fString = fStream.str();

    const char* vCode = vString.c_str();
    const char* fCode = fString.c_str();

    unsigned int vertex, fragment;

    vertex = glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(vertex,1,&vCode,NULL);

    glCompileShader(vertex);

    fragment = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(fragment,1,&fCode,NULL);

    glCompileShader(fragment);

    ID = glCreateProgram();

    glAttachShader(ID,vertex);
    glAttachShader(ID,fragment);

    glLinkProgram(ID);

    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

void Shader::use()
{
    glUseProgram(ID);
}

void Shader::setInt(const std::string &name,
                    int value) const
{
    glUniform1i(
        glGetUniformLocation(ID,name.c_str()),
        value);
}

void Shader::setVec3(const std::string &name,
                     float x,
                     float y,
                     float z) const
{
    glUniform3f(
        glGetUniformLocation(ID,name.c_str()),
        x,y,z);
}

void Shader::setMat4(const std::string &name,
                     const float* value) const
{
    glUniformMatrix4fv(
        glGetUniformLocation(ID,name.c_str()),
        1,
        GL_FALSE,
        value);
}