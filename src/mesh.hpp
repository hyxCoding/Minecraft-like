#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <string>

class Shader;

struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct Texture
{
    unsigned int id;
    std::string type;
};

class Mesh
{
public:
    Mesh(const std::vector<Vertex> &vertices,const std::vector<Texture> &textures,const std::vector<unsigned int> &indices);
    const std::vector<Vertex> &vertices() const;
    const std::vector<Texture> &textures() const;
    const std::vector<unsigned int> &indices() const;
    void draw(Shader &shader);
private:
    void setupMesh();
private:
    unsigned int VAO,VBO,EBO;
    std::vector<Vertex> m_vertices;
    std::vector<Texture> m_textures;
    std::vector<unsigned int> m_indices;
};