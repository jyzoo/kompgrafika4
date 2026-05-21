#define STB_IMAGE_IMPLEMENTATION

#include "stb_image.h"

#include "texture.h"

#include <iostream>

Texture::Texture()
{
    m_id = 0;
}

Texture::~Texture()
{
    glDeleteTextures(1,&m_id);
}

bool Texture::loadFromFile(
    const std::string& path)
{
    stbi_set_flip_vertically_on_load(true);

    unsigned char* data =
        stbi_load(
            path.c_str(),
            &m_width,
            &m_height,
            &m_channels,
            0);

    if(!data)
    {
        std::cout << "Texture load error\n";
        return false;
    }

    GLenum format;

    if(m_channels == 3)
        format = GL_RGB;
    else
        format = GL_RGBA;

    glGenTextures(1,&m_id);

    glBindTexture(GL_TEXTURE_2D,m_id);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_REPEAT);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_REPEAT);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        m_width,
        m_height,
        0,
        format,
        GL_UNSIGNED_BYTE,
        data);

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);

    return true;
}

void Texture::bind(unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);

    glBindTexture(GL_TEXTURE_2D,m_id);
}