#pragma once

#include <glm/glm.hpp>

class Shader;

class Crosshair
{
    public:
        Crosshair(const glm::vec3& color,float aspectRatio,float size = 1.0);
        void draw() const;
        void setColor(const glm::vec3& color);
        void setSize(float size);
        void setAspectRatio(float aspectRatio);
    private:
        void init();

        static Shader* m_shader;
        static unsigned int m_VAO;
        static unsigned int m_VBO;

        glm::vec3 m_color;
        float m_aspectRatio;
        float m_size;
};