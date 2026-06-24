#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "Texture.h"

#include <GL/gl.h>
#include <GL/glu.h>
#include <cstdio>

#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

GLuint loadTexture(const char* path)
{
    int width, height, channels;

    unsigned char* data =
        stbi_load(path, &width, &height, &channels, 0);

    if (!data)
    {
        printf("Could not load image: %s\n", path);
        return 0;
    }

    GLenum format;

    if (channels == 4)
        format = GL_RGBA;
    else if (channels == 3)
        format = GL_RGB;
    else
        format = GL_LUMINANCE;

    GLuint textureID;

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    gluBuild2DMipmaps(
        GL_TEXTURE_2D,
        format,
        width,
        height,
        format,
        GL_UNSIGNED_BYTE,
        data
    );

    stbi_image_free(data);

    return textureID;
}