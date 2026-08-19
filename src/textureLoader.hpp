#pragma once

#include <string>
#include <vector>

class TextureLoader
{
    public:
        TextureLoader(const TextureLoader& other) = delete;
        TextureLoader(TextureLoader&& other) = delete;
        TextureLoader& operator=(const TextureLoader& other) = delete;
        TextureLoader& operator=(TextureLoader&& other) = delete;

        static TextureLoader* instance();
        unsigned int load_2D(const std::string& path,bool flip = false);
        unsigned int loadCubeMap(const std::vector<std::string>& paths,bool flip = false);//right left top bottom front back
    private:
        TextureLoader();
        static TextureLoader* m_instance;
};