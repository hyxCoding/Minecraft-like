#pragma once

#include "entity.hpp"
#include "camera.hpp"
#include <vector>

class Shader;

class EntityManager
{
    public:
        EntityManager(const EntityManager& other) = delete;
        EntityManager(EntityManager&& other) = delete;
        EntityManager& operator=(const EntityManager& other) = delete;
        EntityManager& operator=(EntityManager&& other) = delete;

        static EntityManager* instance();
        ~EntityManager();

        template<typename T,typename... Args>
        T* create(Args&&... args)
        {
            if(m_rubbishBin.size() > 1000)
            {
                clearRubbish();
            }

            T* entity = new T(std::forward<Args>(args)...);
            registerEntity(entity);
            return entity;
        }
        
        void update(float time_step);
        void draw(const Camera& camera);
        
    private:
        EntityManager();        
        void registerEntity(Entity* entity);
        void clearRubbish();

        static EntityManager* m_instance;
        unsigned int m_idCnt;
        std::vector<int> m_entities_free;//m_entities的空位
        std::vector<Entity*> m_entities;
        std::vector<Entity*> m_rubbishBin;

        btDefaultCollisionConfiguration* m_config;
        btCollisionDispatcher* m_dispatcher;
        btDbvtBroadphase* m_broadphase;
        btSequentialImpulseConstraintSolver* m_solver;
        btDiscreteDynamicsWorld* m_world;

        Shader* m_shader;
};