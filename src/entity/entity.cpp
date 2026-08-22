#include "entity.hpp"
#include "model.hpp"
#include "blockManager.hpp"
#include "shader.hpp"
#include <cstring>


Entity::Entity(double time,float mass,float damage,float health,float speed,float jump_height,
const glm::vec3& pos,const CollisionBox& box,Model* model)
: m_isGrounded(false)
, m_mass(mass)
, m_damage(damage)
, m_health(health)
, m_speed(speed)
, m_jump_height(jump_height)
, m_build_time(time)
, m_box(box)
, m_model(model)    
{
    btTransform trans;
    trans.setIdentity();
    trans.setOrigin(btVector3(pos.x, pos.y, pos.z));
    m_motionState = new btDefaultMotionState(trans);

    glm::vec3 scale = box.XYZ() / 2.0f;
    m_collisionShape = new btBoxShape(btVector3(scale.x, scale.y, scale.z));

    m_rigidBody = new btRigidBody(m_mass, m_motionState, m_collisionShape);
    m_rigidBody->setActivationState(DISABLE_DEACTIVATION);
}

Entity::~Entity()
{
    delete m_rigidBody;
    delete m_motionState;
    delete m_collisionShape;
}

void Entity::update()
{   
    btTransform trans = m_rigidBody->getWorldTransform();
    btVector3 p = trans.getOrigin();
    glm::vec3 np = BlockManager::instance()->resolveCollision(glm::vec3(p.x(), p.y(), p.z()),m_box);
    btVector3 v = m_rigidBody->getLinearVelocity();
    for(int i = 0;i < 3;i++)
    {
        if(std::fabs(np[i] - p[i]) > 0.001f)//第i轴发生碰撞
        {
            v[i] = 0.0f;
        }
    }

    if(BlockManager::instance()->isGrounded(np + glm::vec3(0.0f,-0.01f,0.0f),m_box))
    {
        m_rigidBody->setGravity(btVector3(0.0f, 1e-7f, 0.0f));//零重力
        np.y += 0.01f;//留一点空隙
        m_isGrounded = true;
    }

    else
    {
        m_rigidBody->setGravity(btVector3(0.0f, -9.8f, 0.0f));
        m_isGrounded = false;
    }
    trans.setOrigin(btVector3(np.x, np.y, np.z));
    m_rigidBody->setLinearVelocity(v);
    m_rigidBody->setWorldTransform(trans);
    return;
}

void Entity::takeDamage(float amount) { m_health -= amount; }

void Entity::setHealth(float health) { m_health = health; }

void Entity::heal(float amount) { m_health += amount; }

void Entity::setID(unsigned int id) { m_id = id; }

void Entity::setDamage(float damage) { m_damage = damage; }

void Entity::setJumpHeight(float height) { m_jump_height = height; }

void Entity::setSpeed(float speed) { m_speed = speed; }

void Entity::setMass(float mass)
{
    m_mass = mass;
    btVector3 newInertia(0, 0, 0);
    m_collisionShape->calculateLocalInertia(mass,newInertia);
    m_rigidBody->setMassProps(mass,newInertia);
    return;
}

void Entity::setBox(const CollisionBox& box)
{
    m_box = box;
    glm::vec3 scale = box.XYZ() / 2.0f;
    btCollisionShape* newShape = new btBoxShape(btVector3(scale.x, scale.y, scale.z));
    m_rigidBody->setCollisionShape(newShape);
    delete m_collisionShape;
    m_collisionShape = newShape;

    btVector3 newInertia(0, 0, 0);
    m_collisionShape->calculateLocalInertia(m_mass,newInertia);
    m_rigidBody->setMassProps(m_mass,newInertia);
    return;
}

void Entity::setModel(Model* model) { m_model = model; }

void Entity::kill() { m_health = 0.0f; }

bool Entity::isAlive() const { return m_health > m_hp_lower_limit; }

bool Entity::isGrounded() const { return m_isGrounded; }

float Entity::getHealth() const { return m_health; }

float Entity::getDamage() const { return m_damage; }

float Entity::getJumpHeight() const { return m_jump_height; }

float Entity::getSpeed() const { return m_speed; }

float Entity::getMass() const { return m_mass; }

unsigned int Entity::getID() const { return m_id; }

double Entity::getBuildTime() const { return m_build_time; }

glm::vec3 Entity::getPos() const
{
    btVector3 b = m_rigidBody->getWorldTransform().getOrigin();
    return glm::vec3(b.x(), b.y(), b.z());
}

const CollisionBox& Entity::getBox() const { return m_box; }

CollisionBox Entity::getBox() { return m_box; }

Model* Entity::getModel() { return m_model; }

btRigidBody* Entity::getRigidBody() { return m_rigidBody; }

void Entity::draw(Shader* shader) 
{   
    btTransform trans = m_rigidBody->getWorldTransform();
    btVector3 bp = trans.getOrigin();
    btQuaternion bq = trans.getRotation();

    glm::vec3 gp(bp.x(), bp.y(), bp.z());
    glm::quat gq(bq.w(), bq.x(), bq.y(), bq.z());
    
    glm::mat4 model(1.0f);
    model = glm::translate(model, gp);
    model *= glm::mat4_cast(gq);

    shader->use();
    shader->setMat4("model", model);
    m_model->draw(*shader);
}