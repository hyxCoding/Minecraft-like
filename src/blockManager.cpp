#include "blockManager.hpp"
#include "collisionBox.hpp"
#include "shader.hpp"
#include "camera.hpp"
#include <string>
#include <iostream>
#include <glad/glad.h>

BlockManager* BlockManager::m_instance = nullptr;

BlockManager* BlockManager::instance()
{
    if(!m_instance)
    {
        m_instance = new BlockManager();
    }
    return m_instance;
}

BlockManager::BlockManager()
: m_texture_map()
, m_chunk_map()
, m_texture_isCubeMap()
, m_textures()
, m_chunks()
, m_blocks()
, m_blocks_texture_sorted()
, m_blocks_chunk_sorted()
, m_rubbishBin()
, m_blocks_free()
, m_blocks_texture_sorted_free()
{
    float vertices[] = {
        // Back face
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, // Bottom-left
         0.5f,  0.5f, -0.5f,  1.0f,  1.0f, // top-right
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f, // bottom-right         
         0.5f,  0.5f, -0.5f,  1.0f,  1.0f, // top-right
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, // bottom-left
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f, // top-left
        // Front face
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, // bottom-left
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f, // bottom-right
         0.5f,  0.5f,  0.5f,  1.0f,  1.0f, // top-right
         0.5f,  0.5f,  0.5f,  1.0f,  1.0f, // top-right
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f, // top-left
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, // bottom-left
        // Left face
        -0.5f,  0.5f,  0.5f,  1.0f,  1.0f, // top-right
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f, // top-left
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, // bottom-left
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, // bottom-left
        -0.5f, -0.5f,  0.5f,  1.0f,  0.0f, // bottom-right
        -0.5f,  0.5f,  0.5f,  1.0f,  1.0f, // top-right
        // Right face
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f, // top-left
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f, // bottom-right
         0.5f,  0.5f, -0.5f,  1.0f,  1.0f, // top-right         
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f, // bottom-right
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f, // top-left
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f, // bottom-left     
        // Bottom face
        -0.5f, -0.5f, -0.5f,  0.0f,  1.0f, // top-right
         0.5f, -0.5f, -0.5f,  1.0f,  1.0f, // top-left
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f, // bottom-left
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f, // bottom-left
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, // bottom-right
        -0.5f, -0.5f, -0.5f,  0.0f,  1.0f, // top-right
        // Top face
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f, // top-left
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f, // bottom-right
         0.5f,  0.5f, -0.5f,  1.0f,  1.0f, // top-right     
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f, // bottom-right
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f, // top-left
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f  // bottom-left        
    };

    std::string Vertex = "../../res/shader/block_V.glsl";
    std::string Fragment = "../../res/shader/block_F.glsl";
    std::string C_Vertex = "../../res/shader/block_cube_V.glsl";
    std::string C_Fragment = "../../res/shader/block_cube_F.glsl";
    m_shader = new Shader(Vertex,Fragment);
    m_cube_shader = new Shader(C_Vertex,C_Fragment);
    glGenVertexArrays(1,&m_VAO);
    glBindVertexArray(m_VAO);
    glGenBuffers(1,&m_VBO);
    glBindBuffer(GL_ARRAY_BUFFER,m_VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,5 * sizeof(float),(void*)0);
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,5 * sizeof(float),(void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);
};

Block* BlockManager::create(const glm::vec3& pos,unsigned int texture,bool isCubeMap)
{   
    if(m_rubbishBin.size() > 1000)//清除垃圾
    {
        clearRubbish();
    }

    int* out;
    if(!chunkTest(pos,out))//不可放置
    {
        return nullptr;
    }

    Block *block = new Block(pos,texture,isCubeMap);
    int blockIndex = -1;
    if(!m_blocks_free.empty())//有空直接写入
    {
        blockIndex = m_blocks_free.back();
        m_blocks_free.pop_back();
        m_blocks[blockIndex] = block;
    }

    else//否则增加内存
    {
        blockIndex = m_blocks.size();
        m_blocks.push_back(block);
    }

    *out = blockIndex;//写入chunk中值;
    auto it = m_texture_map.find(texture);
    if(it != m_texture_map.end())//已有纹理
    {   
        int texIndex = it->second;
        if(!m_blocks_texture_sorted_free[texIndex].empty())//有空
        {
            m_blocks_texture_sorted[texIndex][m_blocks_texture_sorted_free[texIndex].back()] = blockIndex;
            m_blocks_texture_sorted_free[texIndex].pop_back();
        }

        else
        {
            m_blocks_texture_sorted[texIndex].push_back(blockIndex);
        }
    }

    else
    {
        int size = m_blocks_texture_sorted.size();
        m_texture_map[texture] = size;
        m_texture_isCubeMap.push_back(isCubeMap);
        m_textures.push_back(texture);
        m_blocks_texture_sorted.push_back(std::vector<int>());
        m_blocks_texture_sorted[size].push_back(blockIndex);
        m_blocks_texture_sorted_free.push_back(std::vector<int>());
    }
    return block;
}

void BlockManager::draw(const Camera& camera)
{
    Shader *shader = nullptr;
    int texType;
    glBindVertexArray(m_VAO);
    int i = -1, j = -1;
    for(auto& blocks : m_blocks_texture_sorted)
    {
        i++;
        j = -1;
        if(blocks.size() == 0)
        {
            continue;
        }

        if(m_texture_isCubeMap[i])
        {
            shader = m_cube_shader;
            texType = GL_TEXTURE_CUBE_MAP;
        }

        else
        {
            shader = m_shader;
            texType = GL_TEXTURE_2D;
        }

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(texType,m_textures[i]);
        shader->use();
        shader->setInt("block_texture",1);
        shader->setMat4("project",camera.getProject());
        shader->setMat4("view",camera.getView());
        for(auto& block : blocks)
        {   
            j++;
            if(block == -1)
            {
                continue;
            }
            
            if(!m_blocks[block]->isActive())
            {   
                m_blocks_free.push_back(block);
                m_blocks_texture_sorted_free[i].push_back(j);
                m_rubbishBin.push_back(m_blocks[block]);
                m_blocks[block] = nullptr;
                block = -1;
                continue;
            }
            shader->setVec3("model",m_blocks[block]->pos());
            glDrawArrays(GL_TRIANGLES,0,36);
        }
    }
    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(texType,0);
    return;
}

void BlockManager::clearRubbish()
{
    for(auto& rubbish : m_rubbishBin)
    {
        delete rubbish;
    }
    m_rubbishBin.clear();
    return;
}

Block* BlockManager::rayCast(const glm::vec3& ray,const glm::vec3 origin,glm::vec3* output)
{
    float out;
    float dist = 1e6;
    Block* res = nullptr;
    std::vector<int> chunks = getChunks(origin,glm::vec3(4.0f));
    for(auto& chunk : chunks)
    {
        for(auto& block : m_blocks_chunk_sorted[chunk])
        {   
            if(block == -1)
            {
                continue;
            }

            if(!m_blocks[block] || !m_blocks[block]->isActive())
            {
                block = -1;
                continue;
            }

            if(m_blocks[block]->intersectWith(origin,ray,&out))
            {   
                if(out < dist)
                {
                    res = m_blocks[block];
                    dist = out;
                }
            }
        }
    }

    if(res && output)
    {
        *output = dist * ray + origin;
    }

    return res;
}

glm::vec3 BlockManager::resolveCollision(const glm::vec3& pos,const CollisionBox& box)
{
    glm::vec3 res = pos;
    glm::vec3 out;
    std::vector<int> chunks = getChunks(pos,glm::vec3(2.0f));
    for(auto& chunk : chunks)
    {
        for(auto& block : m_blocks_chunk_sorted[chunk])
        {
            if(block != -1 && m_blocks[block] && m_blocks[block]->collisionWith(res,box,&out))
            {   
                res += out * 1.01f;//增加0.01余量
            }
        }
    }

    return res;
}

unsigned long long BlockManager::coord_to_chunk(const glm::vec3& pos) const//基于chunk -1000 ~ +1000假设的映射
{
    unsigned long long x = (int)(std::floor(pos.x / (float)m_chunk_size)) + 1000;
    unsigned long long y = (int)(std::floor(pos.y / (float)m_chunk_size)) + 1000;
    unsigned long long z = (int)(std::floor(pos.z / (float)m_chunk_size)) + 1000;
    return (x << 42) | (y << 21) | z;
}

int BlockManager::coord_to_index(const glm::vec3& pos) const
{
    int x = (int)(((int)pos.x / m_chunk_size + 1) * m_chunk_size + pos.x) % m_chunk_size;
    int y = (int)(((int)pos.y / m_chunk_size + 1) * m_chunk_size + pos.y) % m_chunk_size;
    int z = (int)(((int)pos.z / m_chunk_size + 1) * m_chunk_size + pos.z) % m_chunk_size;
    return x + y * m_blocks_a_layer + z * m_chunk_size;
}

bool BlockManager::chunkTest(const glm::vec3& pos,int*& out)
{
    unsigned long long chunk = coord_to_chunk(pos);
    int index = coord_to_index(pos);
    auto it = m_chunk_map.find(chunk);
    if(it == m_chunk_map.end())//没有这块内存
    {
        m_chunk_map[chunk] = (int)m_blocks_chunk_sorted.size();
        m_blocks_chunk_sorted.push_back(std::vector<int>(m_blocks_a_chunk,-1));
        m_chunks.push_back(chunk);
        out = &m_blocks_chunk_sorted.back()[index];
        return true;
    }

    else if(m_blocks_chunk_sorted[it->second][index] == -1)//闲置方块
    {
        out = &m_blocks_chunk_sorted[it->second][index];
        return true;
    }
        
    return false; 
}

std::vector<int> BlockManager::getChunks(const glm::vec3& center,const glm::vec3& scale)
{
    glm::vec3 minP = center - scale;
    glm::vec3 maxP = center + scale;
    std::vector<int> res;
    for(float x = minP.x;x < maxP.x + m_chunk_size;x += m_chunk_size)
    {
        for(float y = minP.y;y < maxP.y + m_chunk_size;y += m_chunk_size)
        {
            for(float z = minP.z;z < maxP.z + m_chunk_size;z += m_chunk_size)
            {   
                auto it = m_chunk_map.find(coord_to_chunk(glm::vec3(x,y,z)));
                if(it != m_chunk_map.end())
                {
                    res.push_back(it->second);
                }
            }
        }
    }
    return res;
}

bool BlockManager::hasBlockAt(const glm::vec3& pos)
{   
    auto it = m_chunk_map.find(coord_to_chunk(pos));
    if(it == m_chunk_map.end())
    {
        return false;
    }
    int block = m_blocks_chunk_sorted[it->second][coord_to_index(pos)];
    return (block != -1 && m_blocks[block] && m_blocks[block]->isActive());
}

bool BlockManager::isGrounded(const glm::vec3& pos,const CollisionBox& box)
{
    glm::vec3 scale = box.XYZ() / 2.0f;
    float x = scale.x;
    float y = scale.y;
    float z = scale.z;
    bool res = false;
    for(int i = -1;i <= 1;i++)
    {
        for(int j = -1;j <= 1;j++)
        {
            res |= hasBlockAt(pos + glm::vec3(i * x, -y, j * z));
        }
    }
    return res;
}