#include "mesh.hpp"
#include "shader.hpp"
#include <glad/glad.h>

Mesh::Mesh(const std::vector<Vertex> &vertices,const std::vector<Texture> &textures,const std::vector<unsigned int> &indices)
: m_vertices(vertices)
, m_textures(textures)
, m_indices(indices)
{
    setupMesh();
}
const std::vector<Vertex> &Mesh::vertices() const { return m_vertices; }

const std::vector<Texture> &Mesh::textures() const { return m_textures; }

const std::vector<unsigned int> &Mesh::indices() const { return m_indices; }

void Mesh::draw(Shader &shader)
{
    unsigned int diffuseN = 0;
    unsigned int specularN = 0;
    std::string number;
    for(unsigned int i = 0;i < m_textures.size();i++)
    {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D,m_textures[i].id);
        if(m_textures[i].type == "texture_diffuse")
        {
            number = std::to_string(diffuseN++);
        }

        else if(m_textures[i].type == "texture_specular")
        {
            number = std::to_string(specularN++);
        }
        shader.setInt("material." + m_textures[i].type + "[" + number + "]",i);
    }
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES,m_indices.size(),GL_UNSIGNED_INT,0);
    glBindVertexArray(0);
    return;
}

void Mesh::setupMesh()
{
    glGenVertexArrays(1,&VAO);
    glGenBuffers(1,&VBO);
    glGenBuffers(1,&EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glBufferData(GL_ARRAY_BUFFER,m_vertices.size() * sizeof(Vertex),&m_vertices[0],GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,m_indices.size() * sizeof(unsigned int),&m_indices[0],GL_STATIC_DRAW);

    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof(Vertex,Position));
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof(Vertex,Normal));
    glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof(Vertex,TexCoords));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    return;
}

