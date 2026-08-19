#include "textureLoader.hpp"
#include <stb/stb_image.h>
#include <iostream>
#include <glad/glad.h>


TextureLoader* TextureLoader::m_instance = nullptr;

TextureLoader* TextureLoader::instance()
{
    if(!m_instance)
    {
        m_instance = new TextureLoader();
    }
    return m_instance;
}

TextureLoader::TextureLoader()
{

}

unsigned int TextureLoader::load_2D(const std::string& path,bool flip)
{
    int w,h,nrc;
    unsigned char *data;
    unsigned int texture;
    glGenTextures(1,&texture);
    glBindTexture(GL_TEXTURE_2D,texture);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    stbi_set_flip_vertically_on_load(flip);
    data = stbi_load(path.c_str(),&w,&h,&nrc,0);
    if(!data)
    {
        std::cerr << "load texture 2D failed " << std::endl;;
        return texture;
    }

    int format;
    switch(nrc)
    {
        case 1: format = GL_RED; break;
        case 2: format = GL_RG; break;
        case 3: format = GL_RGB; break;
        case 4: format = GL_RGBA; break;
        default : break;
    }

    glTexImage2D(GL_TEXTURE_2D,0,format,w,h,0,format,GL_UNSIGNED_BYTE,data);
    glBindTexture(GL_TEXTURE_2D,0);
    stbi_set_flip_vertically_on_load(false);
    stbi_image_free(data);
    return texture;
}

unsigned int TextureLoader::loadCubeMap(const std::vector<std::string>& paths,bool flip)
{
    int w,h,nrc,format;
    unsigned char *data;
    unsigned int texture;
    glGenTextures(1,&texture);
    glBindTexture(GL_TEXTURE_CUBE_MAP,texture);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_R,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    stbi_set_flip_vertically_on_load(flip);
    for(unsigned int i = 0;i < 6;i++)
    {
        data = stbi_load(paths[i].c_str(),&w,&h,&nrc,0);
        if(data)
        {
            switch(nrc)
            {
                case 1: format = GL_RED; break;
                case 2: format = GL_RG; break;
                case 3: format = GL_RGB; break;
                case 4: format = GL_RGBA; break;
                default : break;
            }
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,0,format,w,h,0,format,GL_UNSIGNED_BYTE,data);
        }

        else
        {
            std::cerr << "load texture cube failed " << std::endl;
        }
        stbi_image_free(data);
    }
    glBindTexture(GL_TEXTURE_CUBE_MAP,0);
    stbi_set_flip_vertically_on_load(false);
    return texture;
}
