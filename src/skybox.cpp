#include "skybox.hpp"
#include "camera.hpp"
#include "shader.hpp"
#include "textureLoader.hpp"
#include <glad/glad.h>


Shader* SkyBox::m_shader = nullptr;
unsigned int SkyBox::m_VAO;
unsigned int SkyBox::m_VBO;

SkyBox::SkyBox(const std::vector<std::string>& paths)
{
    if(!m_shader)
    {
        init();
    }
    m_texture = TextureLoader::instance()->loadCubeMap(paths);
}

void SkyBox::draw(const Camera& camera)
{
    m_shader->use();
    m_shader->setInt("skybox_texture",1);
    m_shader->setMat4("project",camera.getProject());
    m_shader->setMat4("view",glm::mat4(glm::mat3(camera.getView())));
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_CUBE_MAP,m_texture);
    glBindVertexArray(m_VAO);
    glDrawArrays(GL_TRIANGLES,0,36);
    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
    return;
}

void SkyBox::init()
{
    std::string Vertex = "../../res/shader/skybox_V.glsl";
    std::string Fragment = "../../res/shader/skybox_F.glsl";
    float vertices[] = {
    // positions          
    -1.0f,  1.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

    -1.0f,  1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f,  1.0f
    };

    m_shader = new Shader(Vertex,Fragment);
    glGenVertexArrays(1,&m_VAO);
    glBindVertexArray(m_VAO);
    glGenBuffers(1,&m_VBO);
    glBindBuffer(GL_ARRAY_BUFFER,m_VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);
    return;
}


