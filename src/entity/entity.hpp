#pragma once

#include <glm/glm.hpp>
#include <Bullet/btBulletDynamicsCommon.h>
#include "collisionBox.hpp"

class Model;
class Shader;

class Entity
{
    public:
        Entity(const Entity& other) = delete;
        Entity(Entity&& other) = delete;
        Entity& operator=(const Entity& other) = delete;
        Entity& operator=(Entity&& other) = delete;

        Entity(double time,float mass,float damage,float health,float speed,float jump_height,
            const glm::vec3& pos,const CollisionBox& box,Model* model);

        virtual ~Entity();

        virtual void update();
        void takeDamage(float amount);
        void setHealth(float health);
        void heal(float amount);
        void setID(unsigned int id);
        void setDamage(float damage);
        void setJumpHeight(float height);
        void setSpeed(float speed);
        void setMass(float mass);
        void setBox(const CollisionBox& box);
        void setModel(Model* model);
        void kill();
        void draw(Shader* shader);
        bool isAlive() const;
        bool isGrounded() const;
        float getHealth() const;
        float getDamage() const;
        float getJumpHeight() const;
        float getSpeed() const;
        float getMass() const;
        unsigned int getID() const;
        double getBuildTime() const;
        glm::vec3 getPos() const;
        const CollisionBox& getBox() const;
        CollisionBox getBox();
        Model* getModel();
        btRigidBody* getRigidBody();
    private:
        bool m_isGrounded;
        int m_id;
        float m_mass;
        float m_damage;
        float m_health;
        float m_speed;
        float m_jump_height;
        double m_build_time;//构建时刻
        static constexpr float m_hp_lower_limit = 0.0005f; 
        CollisionBox m_box;
        Model* m_model;
        btRigidBody* m_rigidBody;
        btMotionState* m_motionState;//只在构造rigidBody用一下,记录只为释放内存
        btCollisionShape* m_collisionShape;//同上
};