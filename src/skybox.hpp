#pragma once

#include <vector>
#include <string>

class Camera;
class Shader;

class SkyBox
{
    public:
        SkyBox(const std::vector<std::string>& paths);//right left top bottom front back
        void draw(const Camera& camera);
    private:
        void init();

        unsigned int m_texture;

        static Shader* m_shader;
        static unsigned int m_VAO;
        static unsigned int m_VBO;
};