#include "model.hpp"
#include <iostream>
#include <stb/stb_image.h>
#include <glad/glad.h>


Model::Model(const std::string &path)
{
    loadModel(path);
}

void Model::draw(Shader &shader)
{
    for(auto &mesh : m_meshes)
    {
        mesh.draw(shader);
    }
    return;
}

void Model::loadModel(const std::string &path)
{
    Assimp::Importer import;
    const aiScene *scene = import.ReadFile(path,aiProcess_Triangulate);
    if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cerr << "[ERROR]ASSIMP::" << import.GetErrorString() << std::endl;
        return;
    }
    directory = path.substr(0,path.find_last_of('/')) + "/";
    processNode(scene->mRootNode,scene);
    return;
}

void Model::processNode(aiNode *node,const aiScene *scene)
{
    for(unsigned int i = 0;i < node->mNumMeshes;i++)
    {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
        m_meshes.push_back(processMesh(mesh,scene));
    }

    for(unsigned int i = 0;i < node->mNumChildren;i++)
    {
        processNode(node->mChildren[i],scene);
    }
    return;
}

Mesh Model::processMesh(aiMesh *mesh,const aiScene *scene)
{
    std::vector<Vertex> vertices;
    std::vector<Texture> textures;
    std::vector<unsigned int> indices;
    Vertex vertex;
    for(unsigned int i = 0;i < mesh->mNumVertices;i++)
    {
        vertex.Position.x = mesh->mVertices[i].x;
        vertex.Position.y = mesh->mVertices[i].y;
        vertex.Position.z = mesh->mVertices[i].z;

        vertex.Normal.x = mesh->mNormals[i].x;
        vertex.Normal.y = mesh->mNormals[i].y;
        vertex.Normal.z = mesh->mNormals[i].z;

        if(mesh->mTextureCoords[0])
        {
            vertex.TexCoords.x = mesh->mTextureCoords[0][i].x;
            vertex.TexCoords.y = mesh->mTextureCoords[0][i].y;
        }

        else
        {
            vertex.TexCoords = glm::vec2(0.0f,0.0f);
        }
        vertices.push_back(vertex);
    }

    for(unsigned int i = 0;i < mesh->mNumFaces;i++)
    {
        aiFace &face = mesh->mFaces[i];
        for(unsigned int j = 0;j < face.mNumIndices;j++)
        {
            indices.push_back(face.mIndices[j]);
        }
    }

    if(mesh->mMaterialIndex < scene->mNumMaterials)
    {
        aiMaterial *material = scene->mMaterials[mesh->mMaterialIndex];
        std::vector<Texture> diffuse = loadMaterialTextures(material,aiTextureType_DIFFUSE,"texture_diffuse");
        std::vector<Texture> specular = loadMaterialTextures(material,aiTextureType_SPECULAR,"texture_specular");
        textures.insert(textures.end(),diffuse.begin(),diffuse.end());
        textures.insert(textures.end(),specular.begin(),specular.end());
    }
    return Mesh(vertices,textures,indices);
}

std::vector<Texture> Model::loadMaterialTextures(aiMaterial *mat,aiTextureType type,const std::string &typeName)
{
    std::vector<Texture> textures;
    for(unsigned int i = 0;i < mat->GetTextureCount(type);i++)
    {
        aiString str;
        mat->GetTexture(type,i,&str);
        Texture texture;
        if(!TextureFromFile(texture.id,directory +  std::string(str.C_Str())))
        {
            std::cerr << "[ERROR]load material textures failed" << std::endl;
            continue;
        }
        texture.type = typeName;
        textures.push_back(texture);
    }
    return textures;
}

bool Model::TextureFromFile(unsigned int &texture,const std::string &path)
{
    auto it = m_textureLoaded.find(path);
    if(it != m_textureLoaded.end())
    {
        texture = it->second;
        return true;
    }
    static int w,h,nrc;
    static unsigned char *data;
    glGenTextures(1,&texture);
    glBindTexture(GL_TEXTURE_2D,texture);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    data = stbi_load(path.c_str(),&w,&h,&nrc,0);
    if(!data)
    {
        return false;
    }
    m_textureLoaded[path] = texture;
    unsigned int format;
    switch(nrc)
    {
        case 1 : format = GL_RED; break;
        case 2 : format = GL_RG; break;
        case 3 : format = GL_RGB; break;
        case 4 : format = GL_RGBA; break; 
    }
    glTexImage2D(GL_TEXTURE_2D,0,format,w,h,0,format,GL_UNSIGNED_BYTE,data);
    stbi_image_free(data);
    return true;
}