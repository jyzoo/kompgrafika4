#pragma once

#include <glad/glad.h>
#include <string>

class Texture
{
public:

    Texture();

    ~Texture();

    bool loadFromFile(
        const std::string& path);

    void bind(
        unsigned int unit = 0) const;

private:

    unsigned int m_id;

    int m_width;
    int m_height;
    int m_channels;
};