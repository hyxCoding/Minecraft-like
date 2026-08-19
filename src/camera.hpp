#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera
{
public:
    Camera(const glm::vec3 &_up);
    void setPos(const glm::vec3 &_pos);
    void setTarget(const glm::vec3 &_target);
    void setFov(float _fov);
    void setAspectRatio(float _aspectRatio);
    void setNear(float _near);
    void setFar(float _far);
    glm::vec3 getPos() const;
    const glm::mat4 &getView() const;
    const glm::mat4 &getProject() const;
    glm::vec3 getRay() const;
    void update();
private:
    glm::vec3 m_pos;
    glm::vec3 m_target;
    glm::vec3 m_up;
    glm::mat4 m_view;
    glm::mat4 m_project;
    float m_near,m_far;
    float m_fov;
    float m_aspectRatio;
};