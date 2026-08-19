#pragma once
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <map>

class Shader
{
public:
    Shader(const std::string &vertex,const std::string &fragment,const std::string &geometry = "");
    unsigned int ID() const;
    void use();
    void setInt(const std::string &name,int val);
    void setFloat(const std::string &name,float val);
    void setVec3(const std::string &name,const glm::vec3 &vec);
    void setMat4(const std::string &name,const glm::mat4 &mat);
    void uniformBlockBinding(const std::string &name,int bindP);
    
private:
    int findLoc(const std::string &name);
    unsigned int getUBI(const std::string &name);
private:
    unsigned int m_id;
    std::map<std::string,int> m_cache;
};