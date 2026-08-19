#include "collisionBox.hpp"

CollisionBox::CollisionBox(float scale_x,float scale_y,float scale_z)
: m_scale_x(scale_x)
, m_scale_y(scale_y)
, m_scale_z(scale_z)
{

}

float CollisionBox::X() const { return m_scale_x; }

float CollisionBox::Y() const { return m_scale_y; }

float CollisionBox::Z() const { return m_scale_z; }

glm::vec3 CollisionBox::XYZ() const { return glm::vec3(m_scale_x,m_scale_y,m_scale_z); }