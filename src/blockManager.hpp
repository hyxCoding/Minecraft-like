#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <map>
#include <unordered_map>
#include "block.hpp"

class Shader;
class Camera;
class CollisionBox;

class BlockManager
{
    public:
        BlockManager(const BlockManager &other) = delete;
        BlockManager(BlockManager &&other) = delete;
        BlockManager& operator=(const BlockManager &other) = delete;
        BlockManager& operator=(BlockManager &&other) = delete;

        static BlockManager* instance();
        Block* create(const glm::vec3& pos,unsigned int texture,bool isCubeMap);
        void draw(const Camera& camera);
        void clearRubbish();
        Block* rayCast(const glm::vec3& ray,const glm::vec3 origin,glm::vec3* output = nullptr);
        glm::vec3 resolveCollision(const glm::vec3& pos,const CollisionBox& box);
        std::vector<int> getChunks(const glm::vec3& center,const glm::vec3& scale);
        bool hasBlockAt(const glm::vec3& pos);
        bool isGrounded(const glm::vec3& pos,const CollisionBox& box);
    private:
        BlockManager();
        unsigned long long coord_to_chunk(const glm::vec3& pos) const;//坐标转块索引
        int coord_to_index(const glm::vec3& pos) const;//坐标转为块内索引
        bool chunkTest(const glm::vec3& pos,int*& out);//块测试，检测对应位置是否有方块
        static BlockManager* m_instance;
        const int m_chunk_size = 5;//块边长
        const int m_blocks_a_chunk = 125;
        const int m_blocks_a_layer = 25;
        unsigned int m_VAO;
        unsigned int m_VBO;
        Shader* m_shader;
        Shader* m_cube_shader;
        std::map<unsigned int,int> m_texture_map;//纹理索引映射到m_blocks_texture_sorted索引
        std::unordered_map<unsigned long long,int> m_chunk_map;//块的索引映射chunk_sorted下标
        std::vector<bool> m_texture_isCubeMap;
        std::vector<unsigned int> m_textures;
        std::vector<unsigned long long> m_chunks;//记录chunk_sorted下标对应块索引
        std::vector<Block*> m_blocks;
        std::vector<std::vector<int>> m_blocks_texture_sorted;//按纹理排序
        std::vector<std::vector<int>> m_blocks_chunk_sorted;//按坐标排序
        std::vector<Block*> m_rubbishBin;//垃圾桶
        std::vector<int> m_blocks_free;//记录空闲位置
        std::vector<std::vector<int>> m_blocks_texture_sorted_free;
};