#include "player.hpp"

Player::Player(double time,float mass,float damage,float health,float speed,float jump_height,
const glm::vec3& pos,const CollisionBox& box,Model* model,Camera* camera)
: Entity(time,mass,damage,health,speed,jump_height,pos,box,model)
, m_camera(camera)
{

}

void Player::setCamera(Camera* camera) { m_camera = camera; }

Camera* Player::getCamera() { return m_camera; }

void Player::update()
{
    Entity::update();
    btVector3 b = Entity::getRigidBody()->getWorldTransform().getOrigin();
    glm::vec3 g = glm::vec3(b.x(), b.y(), b.z());
    m_camera->setOrigin(g);
    m_camera->update();
    return;
}