#include "shader.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <glad/glad.h>

Shader::Shader(const std::string &vertex,const std::string &fragment,const std::string &geometry)
{
    std::ifstream vertexFile(vertex);
    std::ifstream fragmentFile(fragment);
    std::ifstream geometryFile;
    bool flag = false;
    unsigned int vertexShader,fragmentShader,geometryShader;
    if(!geometry.empty())
    {
        geometryFile.open(geometry);
        flag = true;
    }

    if(vertexFile.is_open() && fragmentFile.is_open() && (!flag || geometryFile.is_open()))
    {
        char infoLog[512];
        const char *file;
        std::string str;
        int success;
        std::stringstream vs,fs,gs;
        vs << vertexFile.rdbuf();
        fs << fragmentFile.rdbuf();
        str = vs.str();
        file = str.c_str();
        vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader,1,&file,NULL);
        glCompileShader(vertexShader);
        glGetShaderiv(vertexShader,GL_COMPILE_STATUS,&success);
        if(!success)
        {   
            glGetShaderInfoLog(vertexShader,512,NULL,infoLog);
            std::cerr << "[ERROR] vertex shader compile error : " << infoLog << std::endl;
            return;
        }
        str = fs.str();
        file = str.c_str();
        fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader,1,&file,NULL);
        glCompileShader(fragmentShader);
        glGetShaderiv(fragmentShader,GL_COMPILE_STATUS,&success);
        if(!success)
        {
            glGetShaderInfoLog(fragmentShader,512,NULL,infoLog);
            std::cerr << "[ERROR] fragment shader compile error : " << infoLog << std::endl;
            return;
        }

        if(flag)
        {
            gs << geometryFile.rdbuf();
            str = gs.str();
            file = str.c_str();
            geometryShader = glCreateShader(GL_GEOMETRY_SHADER);
            glShaderSource(geometryShader,1,&file,NULL);
            glCompileShader(geometryShader);
            glGetShaderiv(geometryShader,GL_COMPILE_STATUS,&success);
            if(!success)
            {
                glGetShaderInfoLog(geometryShader,512,NULL,infoLog);
                std::cerr << "[ERROR] geometry shader compile error : " << infoLog << std::endl;
                return;
            }
        }

        this->m_id = glCreateProgram();
        glAttachShader(m_id,vertexShader);
        glAttachShader(m_id,fragmentShader);
        if(flag)
        {
            glAttachShader(m_id,geometryShader);
        }
        glLinkProgram(m_id);
        glGetProgramiv(m_id,GL_LINK_STATUS,&success);
        if(!success)
        {
            glGetProgramInfoLog(m_id,512,NULL,infoLog);
            std::cerr << "[ERROR] program error : " << infoLog << std::endl;
            return;
        }
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        if(flag)
        {
            glDeleteShader(geometryShader);
            geometryFile.close();
        }
        vertexFile.close();
        fragmentFile.close();
    }
    else
    {
        std::cerr << "[ERROR] fail to open shader files" << std::endl;
    }
}

unsigned int Shader::ID() const
{
    return m_id;
}

void Shader::use()
{
    glUseProgram(m_id);
    return;
}

void Shader::setInt(const std::string &name,int val)
{
    glUniform1i(findLoc(name),val);
    return;
}

void Shader::setFloat(const std::string &name,float val)
{
    glUniform1f(findLoc(name),val);
    return;
}

void Shader::setVec3(const std::string &name,const glm::vec3 &vec)
{   
    glUniform3fv(findLoc(name),1,glm::value_ptr(vec));
    return;
}

void Shader::setMat4(const std::string &name,const glm::mat4 &mat)
{
    glUniformMatrix4fv(findLoc(name),1,GL_FALSE,glm::value_ptr(mat));
    return;
}

void Shader::uniformBlockBinding(const std::string &name,int bindP)
{
    unsigned int index = getUBI(name);
    glUniformBlockBinding(m_id,index,bindP);
    return;
}

int Shader::findLoc(const std::string &name)
{
    int loc;
    auto it = m_cache.find(name);
    if(it == m_cache.end())
    {
        loc = glGetUniformLocation(m_id,name.c_str());
        if(loc == -1)
        {
            std::cerr << "[ERROR] failed to get uniform location ->" << name <<  std::endl;
            return -1;
        }
        m_cache[name] = loc;
    }
    
    else
    {
        loc = it->second;
    }
    return loc;
}

unsigned int Shader::getUBI(const std::string &name)
{
    unsigned int loc;
    auto it = m_cache.find(name);
    if(it == m_cache.end())
    {
        loc = glGetUniformBlockIndex(m_id,name.c_str());
        if(loc == GL_INVALID_INDEX)
        {
            std::cerr << "[ERROR] failed to get uniform block index " << std::endl;
            return GL_INVALID_INDEX;
        }
        m_cache[name] = loc;
    }
    
    else
    {
        loc = it->second;
    }
    return loc;
}