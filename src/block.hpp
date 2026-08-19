#pragma once

#include <glm/glm.hpp>

class CollisionBox;
class Camera;

class Block
{
    public:
        static bool prePlaceTest(const glm::vec3& m_pos,const CollisionBox& o_box,const glm::vec3& o_pos);
        Block(const glm::vec3& pos,unsigned int texture,bool isCubeMap);
        bool collisionWith(const glm::vec3& pos,const CollisionBox& collisionBox,glm::vec3* out = nullptr) const;
        bool intersectWith(const glm::vec3& origin,const glm::vec3& ray,float* out = nullptr) const;
        glm::vec3 pos() const;
        const CollisionBox& box() const;
        unsigned int texture() const;
        bool isActive() const;
        bool isCubeMap() const;
        void destroy();
        void setPos(const glm::vec3& pos);
    private:
        static CollisionBox m_collisionBox;

        bool m_deleteLater;
        bool m_isCubeMap;
        unsigned int m_texture;
        glm::vec3 m_pos;
};