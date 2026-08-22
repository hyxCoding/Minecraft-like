#include "entityManager.hpp"
#include "shader.hpp"
#include <utility>

EntityManager* EntityManager::m_instance = nullptr;

EntityManager* EntityManager::instance()
{
    if(!m_instance)
    {
        m_instance = new EntityManager();
    }
    return m_instance;
}

EntityManager::EntityManager()
: m_idCnt(0)
, m_entities_free()
, m_entities()
, m_rubbishBin()
{
    m_config = new btDefaultCollisionConfiguration();
    m_dispatcher = new btCollisionDispatcher(m_config);
    m_broadphase = new btDbvtBroadphase();
    m_solver = new btSequentialImpulseConstraintSolver();

    m_world = new btDiscreteDynamicsWorld(
        m_dispatcher,
        m_broadphase,
        m_solver,
        m_config
    );

    m_world->setGravity(btVector3(0.0f, -9.8f, 0.0f));

    const std::string Vertex = "../../res/shader/entity_V.glsl";
    const std::string Fragment = "../../res/shader/entity_F.glsl";

    m_shader = new Shader(Vertex,Fragment);
}  

EntityManager::~EntityManager()
{
    delete m_world;
    delete m_solver;
    delete m_broadphase;
    delete m_dispatcher;
    delete m_config;
    delete m_shader;
}

void EntityManager::registerEntity(Entity* entity)
{
    entity->setID(m_idCnt++);
    if(!m_entities_free.empty())
    {
        m_entities[m_entities_free.back()] = entity;
        m_entities_free.pop_back();
    }

    else
    {
        m_entities.push_back(entity);
    }
    m_world->addRigidBody(entity->getRigidBody());
    return;
}

void EntityManager::update(float time_step)
{
    int size = m_entities.size();
    for(int i = 0;i < size;i++)
    {
        if(!m_entities[i]) { continue; }
        if(!m_entities[i]->isAlive())
        {
            m_world->removeRigidBody(m_entities[i]->getRigidBody());
            m_rubbishBin.push_back(m_entities[i]);
            m_entities_free.push_back(i);
            m_entities[i] = nullptr;
            continue;
        }
        m_entities[i]->update();
    }
    m_world->stepSimulation(time_step,5);
    return;
}

void EntityManager::draw(const Camera& camera)
{   
    m_shader->use();
    m_shader->setMat4("view",camera.getView());
    m_shader->setMat4("project",camera.getProject());
    for(auto& entity : m_entities)
    {
        if(entity && entity->isAlive())
        {
            entity->draw(m_shader);
        }
    }
    return;
}

void EntityManager::clearRubbish()
{
    for(auto& rubbish : m_rubbishBin)
    {
        delete rubbish;
    }
    m_rubbishBin.clear();
    return;
}