#include "crosshair.hpp"
#include "shader.hpp"
#include <glad/glad.h>
#include <string>

Shader* Crosshair::m_shader = nullptr;

unsigned int Crosshair::m_VAO;

unsigned int Crosshair::m_VBO;

Crosshair::Crosshair(const glm::vec3& color,float aspectRatio,float size)
: m_color(color)
, m_aspectRatio(aspectRatio)
, m_size(size)
{
    if(!m_shader)
    {
        init();
    }
}

void Crosshair::draw() const
{
    m_shader->use();
    m_shader->setFloat("size",m_size);
    m_shader->setFloat("aspectRatio",m_aspectRatio);
    m_shader->setVec3("color",m_color);
    glBindVertexArray(m_VAO);
    glDrawArrays(GL_LINES,0,4);
    glBindVertexArray(0);
    return;
}

void Crosshair::setColor(const glm::vec3& color) { m_color = color; }

void Crosshair::setSize(float size) { m_size = size; }

void Crosshair::setAspectRatio(float aspectRatio) { m_aspectRatio = aspectRatio; }

void Crosshair::init()
{
    const std::string Vertex = "../../res/shader/crosshair_V.glsl";
    const std::string Fragment = "../../res/shader/crosshair_F.glsl";
    float vertices[] = 
    {
        -0.1f,  0.0f,
         0.1f,  0.0f,
         0.0f, -0.1f,
         0.0f,  0.1f
    };
    m_shader = new Shader(Vertex,Fragment);
    glGenVertexArrays(1,&m_VAO);
    glBindVertexArray(m_VAO);
    glGenBuffers(1,&m_VBO);
    glBindBuffer(GL_ARRAY_BUFFER,m_VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);
    return;
}
