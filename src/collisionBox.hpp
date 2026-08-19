#pragma once

#include <glm/glm.hpp>

class CollisionBox
{
    public:
        CollisionBox(float scale_x,float scale_y,float scale_z);
        float X() const;
        float Y() const;
        float Z() const;
        glm::vec3 XYZ() const;
    private:
        float m_scale_x, m_scale_y, m_scale_z;
};