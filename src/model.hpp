#pragma once

#include <map>
#include <string>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "mesh.hpp"

class Shader;
class Mesh;
class Texture;

class Model
{
public:
    Model(const std::string &path);
    void draw(Shader &shader);
private:
    void loadModel(const std::string &path);
    void processNode(aiNode *node,const aiScene *scene);
    Mesh processMesh(aiMesh *mesh,const aiScene *scene);
    std::vector<Texture> loadMaterialTextures(aiMaterial *mat,aiTextureType type,const std::string &typeName);   
    bool TextureFromFile(unsigned int &texture,const std::string &path);
private:
    std::vector<Mesh> m_meshes;
    std::string directory;
    std::map<std::string,unsigned int> m_textureLoaded;
};
