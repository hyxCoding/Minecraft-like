#include "block.hpp"
#include "collisionBox.hpp"
#include <cmath>
#include <algorithm>

CollisionBox Block::m_collisionBox(1.0f, 1.0f, 1.0f);

bool Block::prePlaceTest(const glm::vec3& m_pos,const CollisionBox& o_box,const glm::vec3& o_pos)
{
    glm::vec3 m_scale = m_collisionBox.XYZ() / 2.0f;
    glm::vec3 o_scale = o_box.XYZ() / 2.0f;
    glm::vec3 m_min = m_pos - m_scale;
    glm::vec3 m_max = m_pos + m_scale;
    glm::vec3 o_min = o_pos - o_scale;
    glm::vec3 o_max = o_pos + o_scale;
    glm::vec3 sub1 = m_min - o_max;
    glm::vec3 sub2 = m_max - o_min;
    bool canPlace = true;
    if(sub1[0] < 0.0f && sub1[1] < 0.0f && sub1[2] < 0.0f
    && sub2[0] > 0.0f && sub2[1] > 0.0f && sub2[2] > 0.0f)
    {
        canPlace = false;
    }
    return canPlace;    
}

Block::Block(const glm::vec3& pos,unsigned int texture,bool isCubeMap)
: m_deleteLater(false)
, m_isCubeMap(isCubeMap)
, m_texture(texture)
, m_pos(pos)
{

}

bool Block::collisionWith(const glm::vec3& pos,const CollisionBox& collisionBox,glm::vec3* out) const
{
    glm::vec3 m_scale = m_collisionBox.XYZ() / 2.0f;
    glm::vec3 o_scale = collisionBox.XYZ() / 2.0f;
    glm::vec3 m_min = m_pos - m_scale;
    glm::vec3 m_max = m_pos + m_scale;
    glm::vec3 o_min = pos - o_scale;
    glm::vec3 o_max = pos + o_scale;
    glm::vec3 sub1 = m_min - o_max;
    glm::vec3 sub2 = m_max - o_min;
    bool collision = false;
    if(sub1[0] < 0.0f && sub1[1] < 0.0f && sub1[2] < 0.0f
    && sub2[0] > 0.0f && sub2[1] > 0.0f && sub2[2] > 0.0f)
    {
        collision = true;
    }

    if(collision && out)
    {
        *out = glm::vec3(0.0f,0.0f,0.0f);
        int index = 0;
        float min = 1e6;
        for(int i = 0;i < 3;i++)
        {
            if(std::fabs(sub1[i]) < std::fabs(min))
            {
                index = i;
                min = sub1[i];
            }
    
            if(std::fabs(sub2[i]) < std::fabs(min))
            {
                index = i;
                min = sub2[i];
            }
        }
        (*out)[index] = min;
    }
    return collision;
}

bool Block::intersectWith(const glm::vec3& origin,const glm::vec3& ray,float* out) const
{
    float tMin = -1e6;
    float tMax = 1e6;
    glm::vec3 scale = m_collisionBox.XYZ() / 2.0f;
    glm::vec3 min = m_pos - scale;
    glm::vec3 max = m_pos + scale;
    for(int i = 0;i < 3;i++)
    {
        if(std::fabs(ray[i]) < 1e-6)//几乎平行
        {
            if(origin[i] < min[i] || origin[i] > max[i])
            {
                return false;
            }
        }

        else
        {
            float mul = 1.0f / ray[i];
            float tn = (min[i] - origin[i]) * mul;
            float tx = (max[i] - origin[i]) * mul;
            if(tn > tx)
            {
                std::swap(tn,tx);
            }
            tMin = std::max(tn,tMin);
            tMax = std::min(tx,tMax);
            if(tMin > tMax)
            {
                return false;
            }
        }
    }
    if(out)
    {
        *out = tMin;
    }

    return tMax > 0.0f;
}

glm::vec3 Block::pos() const { return m_pos; }

const CollisionBox& Block::box() const { return m_collisionBox; }

unsigned int Block::texture() const { return m_texture; }

bool Block::isActive() const { return !m_deleteLater; }

bool Block::isCubeMap() const { return m_isCubeMap; }

void Block::destroy() { m_deleteLater = true; }

void Block::setPos(const glm::vec3& pos) { m_pos = pos;}