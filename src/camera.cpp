#include <glad/glad.h>
#include "camera.hpp"

Camera::Camera(const glm::vec3 &_up,const glm::vec3& offset)
: m_up(_up)
, m_offset(offset)
{
    
}

void Camera::setOrigin(const glm::vec3 &_origin)
{
    m_origin = _origin;
    m_pos = _origin + m_offset;
    return;
}

void Camera::setFront(const glm::vec3 &_front) { m_front = _front; }

void Camera::setFov(float _fov) { m_fov = _fov; }

void Camera::setAspectRatio(float _aspectRatio) { m_aspectRatio = _aspectRatio; }

void Camera::setNear(float _near) { m_near = _near; }

void Camera::setFar(float _far) { m_far = _far; }

glm::vec3 Camera::getPos() const { return m_pos; }

const glm::mat4 &Camera::getView() const { return m_view; }

const glm::mat4 &Camera::getProject() const { return m_project; }

void Camera::update()
{
    m_view = glm::lookAt(m_pos,m_pos + m_front,m_up);
    m_project = glm::perspective(glm::radians(m_fov),m_aspectRatio,m_near,m_far);
    return;
}

glm::vec3 Camera::getRay() const
{
    glm::vec4 rayEye = glm::vec4(0.0f,0.0f,-1.0f,0.0f);
    glm::vec3 rayWorld = glm::vec3(glm::inverse(m_view) * rayEye);
    return glm::normalize(rayWorld);
}