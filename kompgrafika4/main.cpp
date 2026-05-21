#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>

#include "shader.h"
#include "texture.h"
#include "cube_data.h"

void framebuffer_size_callback(GLFWwindow* window,
                               int width,
                               int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    glfwWindowHint(GLFW_OPENGL_PROFILE,
                   GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window =
        glfwCreateWindow(
            800,
            600,
            "Lab4",
            NULL,
            NULL);

    if (window == NULL)
    {
        std::cout << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(
        (GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to init GLAD\n";
        return -1;
    }

    glViewport(0,0,800,600);

    glfwSetFramebufferSizeCallback(
        window,
        framebuffer_size_callback);

    glEnable(GL_DEPTH_TEST);

    std::vector<Vertex> vertices =
        Cube::getVertices();

    std::vector<unsigned int> indices =
        Cube::getIndices();

    GLuint VAO,VBO,EBO;

    glGenVertexArrays(1,&VAO);
    glGenBuffers(1,&VBO);
    glGenBuffers(1,&EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER,VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW);

    glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        EBO);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW);

    // POSITION
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, position));

    glEnableVertexAttribArray(0);

    // NORMAL
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, normal));

    glEnableVertexAttribArray(1);

    // TEXCOORD
    glVertexAttribPointer(
        2,
        2,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, texCoord));

    glEnableVertexAttribArray(2);

    Shader shader(
        "shaders/vertex.glsl",
        "shaders/fragment.glsl");

    Texture texture;

    texture.loadFromFile(
        "textures/container.jpg");

    shader.use();

    shader.setInt("uTexture",0);

    while(!glfwWindowShouldClose(window))
    {
        glClearColor(
            0.2f,
            0.3f,
            0.3f,
            1.0f);

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT);

        shader.use();

        glm::mat4 model =
            glm::mat4(1.0f);

        model =
            glm::rotate(
                model,
                (float)glfwGetTime(),
                glm::vec3(1.0f,1.0f,0.0f));

        glm::mat4 view =
            glm::lookAt(
                glm::vec3(0.0f,0.0f,3.0f),
                glm::vec3(0.0f,0.0f,0.0f),
                glm::vec3(0.0f,1.0f,0.0f));

        glm::mat4 projection =
            glm::perspective(
                glm::radians(45.0f),
                800.0f / 600.0f,
                0.1f,
                100.0f);

        shader.setMat4(
            "uModel",
            glm::value_ptr(model));

        shader.setMat4(
            "uView",
            glm::value_ptr(view));

        shader.setMat4(
            "uProjection",
            glm::value_ptr(projection));

        shader.setVec3(
            "uLightPos",
            1.2f,
            1.0f,
            2.0f);

        shader.setVec3(
            "uViewPos",
            0.0f,
            0.0f,
            3.0f);

        shader.setVec3(
            "uLightColor",
            1.0f,
            1.0f,
            1.0f);

        texture.bind(0);

        glBindVertexArray(VAO);

        glDrawElements(
            GL_TRIANGLES,
            indices.size(),
            GL_UNSIGNED_INT,
            0);

        glfwSwapBuffers(window);

        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}