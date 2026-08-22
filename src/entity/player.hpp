#pragma once

#include "entity.hpp"
#include "camera.hpp"

class Player : public Entity
{
    public:
        Player(const Player& other) = delete;
        Player(Player&& other) = delete;
        Player& operator=(const Player& other) = delete;
        Player& operator=(Player&& other) = delete;

        Player(double time,float mass,float damage,float health,float speed,float jump_height,
        const glm::vec3& pos,const CollisionBox& box,Model* model,Camera* camera);
        
        void setCamera(Camera* camera);
        Camera* getCamera();
        void update() override;

    private:
        Camera* m_camera;
};