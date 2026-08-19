#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stb/stb_image.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include "shader.hpp"
#include "camera.hpp"
#define UNUSED(x) ((void*)(&x))
#define FREE_TEXTURE GL_TEXTURE15
using std::cin;
using std::cout;
using std::endl;
using std::sin;
using std::cos;

void delFrameBuffer();
void genFrameBuffer(int w,int h);

const std::string vertexShaderPath = "../../res/shader/vertexShader.glsl";
const std::string fragmentShaderPath = "../../res/shader/fragmentShader.glsl";
const std::string lightV = "../../res/shader/light_V.glsl";
const std::string lightF = "../../res/shader/light_F.glsl";
const std::string lightFout = "../../res/shader/light_F_outLine.glsl";
const std::string grassF = "../../res/shader/grass_F.glsl";
const std::string grassV = "../../res/shader/grass_V.glsl";
const std::string frameBufferV = "../../res/shader/frameBuffer_V.glsl";
const std::string frameBufferF = "../../res/shader/frameBuffer_F.glsl";
const std::string skyBoxV = "../../res/shader/skyBox_V.glsl";
const std::string skyBoxF = "../../res/shader/skyBox_F.glsl";
const std::string mirrorV = "../../res/shader/mirror_V.glsl";
const std::string mirrorF = "../../res/shader/mirror_F.glsl";
const std::string testV = "../../res/shader/test_V.glsl";
const std::string testG = "../../res/shader/test_G.glsl";
const std::string testF = "../../res/shader/test_F.glsl";
const std::string shadowV = "../../res/shader/shadow_V.glsl";
const std::string shadowF = "../../res/shader/shadow_F.glsl";

const std::string textureP1 = "../../res/image/container2.png";
const std::string textureP2 = "../../res/image/container2_specular.png";
const std::string grass_textureP = "../../res/image/grass.png";

const std::string skyBoxFaces[] = 
{
    "../../res/skyBox/skybox1/right.jpg",
    "../../res/skyBox/skybox1/left.jpg",
    "../../res/skyBox/skybox1/top.jpg",
    "../../res/skyBox/skybox1/bottom.jpg",
    "../../res/skyBox/skybox1/front.jpg",
    "../../res/skyBox/skybox1/back.jpg"
};//右左上下前后

char infoLog[512];
float vertices[] = {
    // Back face
    -0.5f, -0.5f, -0.5f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, // Bottom-left
     0.5f,  0.5f, -0.5f, 0.0f,  0.0f, -1.0f, 1.0f, 1.0f, // top-right
     0.5f, -0.5f, -0.5f, 0.0f,  0.0f, -1.0f, 1.0f, 0.0f, // bottom-right         
     0.5f,  0.5f, -0.5f, 0.0f,  0.0f, -1.0f, 1.0f, 1.0f, // top-right
    -0.5f, -0.5f, -0.5f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, // bottom-left
    -0.5f,  0.5f, -0.5f, 0.0f,  0.0f, -1.0f, 0.0f, 1.0f, // top-left
    // Front face
    -0.5f, -0.5f,  0.5f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, // bottom-left
     0.5f, -0.5f,  0.5f, 0.0f,  0.0f, 1.0f, 1.0f, 0.0f, // bottom-right
     0.5f,  0.5f,  0.5f, 0.0f,  0.0f, 1.0f, 1.0f, 1.0f, // top-right
     0.5f,  0.5f,  0.5f, 0.0f,  0.0f, 1.0f, 1.0f, 1.0f, // top-right
    -0.5f,  0.5f,  0.5f, 0.0f,  0.0f, 1.0f, 0.0f, 1.0f, // top-left
    -0.5f, -0.5f,  0.5f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, // bottom-left
    // Left face
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f, // top-right
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 1.0f, // top-left
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f, // bottom-left
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f, // bottom-left
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 0.0f, // bottom-right
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f, // top-right
    // Right face
     0.5f,  0.5f,  0.5f, 1.0f,  0.0f,  0.0f, 1.0f, 0.0f, // top-left
     0.5f, -0.5f, -0.5f, 1.0f,  0.0f,  0.0f, 0.0f, 1.0f, // bottom-right
     0.5f,  0.5f, -0.5f, 1.0f,  0.0f,  0.0f, 1.0f, 1.0f, // top-right         
     0.5f, -0.5f, -0.5f, 1.0f,  0.0f,  0.0f, 0.0f, 1.0f, // bottom-right
     0.5f,  0.5f,  0.5f, 1.0f,  0.0f,  0.0f, 1.0f, 0.0f, // top-left
     0.5f, -0.5f,  0.5f, 1.0f,  0.0f,  0.0f, 0.0f, 0.0f, // bottom-left     
    // Bottom face
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f,  0.0f, 0.0f, 1.0f, // top-right
     0.5f, -0.5f, -0.5f, 0.0f, -1.0f,  0.0f, 1.0f, 1.0f, // top-left
     0.5f, -0.5f,  0.5f, 0.0f, -1.0f,  0.0f, 1.0f, 0.0f, // bottom-left
     0.5f, -0.5f,  0.5f, 0.0f, -1.0f,  0.0f, 1.0f, 0.0f, // bottom-left
    -0.5f, -0.5f,  0.5f, 0.0f, -1.0f,  0.0f, 0.0f, 0.0f, // bottom-right
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f,  0.0f, 0.0f, 1.0f, // top-right
    // Top face
    -0.5f,  0.5f, -0.5f, 0.0f,  1.0f,  0.0f, 0.0f, 1.0f, // top-left
     0.5f,  0.5f,  0.5f, 0.0f,  1.0f,  0.0f, 1.0f, 0.0f, // bottom-right
     0.5f,  0.5f, -0.5f, 0.0f,  1.0f,  0.0f, 1.0f, 1.0f, // top-right     
     0.5f,  0.5f,  0.5f, 0.0f,  1.0f,  0.0f, 1.0f, 0.0f, // bottom-right
    -0.5f,  0.5f, -0.5f, 0.0f,  1.0f,  0.0f, 0.0f, 1.0f, // top-left
    -0.5f,  0.5f,  0.5f, 0.0f,  1.0f,  0.0f, 0.0f, 0.0f  // bottom-left        
};

float grass_vertices[] = 
{
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f, 1.0f, 0.0f,
     0.5f,  0.5f,  0.5f, 1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f, 1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f, 0.0f, 1.0f,

    -0.5f, -0.5f,  0.5f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f, 1.0f, 1.0f,
    -0.5f, -0.5f,  0.5f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f, 1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f, 0.0f, 1.0f
};

float frameBuffer_vertices[] =
{
    -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
     1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
     1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
    -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
     1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
    -1.0f,  1.0f, 0.0f, 0.0f, 1.0f
};

float skyboxVertices[] = {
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

glm::vec3 cubes[10] =
{
    glm::vec3(0.0f,0.0f,0.0f),
    glm::vec3(1.0f,0.0f,0.0f),
    glm::vec3(2.0f,0.0f,0.0f),
    glm::vec3(0.0f,0.0f,-1.0f),
    glm::vec3(1.0f,0.0f,-1.0f),
    glm::vec3(2.0f,0.0f,-1.0f),
    glm::vec3(0.0f,0.0f,-2.0f),
    glm::vec3(1.0f,0.0f,-2.0f),
    glm::vec3(2.0f,0.0f,-2.0f),
    glm::vec3(0.0f,1.0f,-2.0f)
};

glm::vec3 grassPos = glm::vec3(0.0f,1.0f,0.0f);

float moveStep = 0.1f;
float pitch = 0.0f;
float yaw = 270.0f;
float fov = 45.0;

int screen_width = 800;
int screen_height = 600;
unsigned int lightVAO;
unsigned int VBO;
unsigned int VAO;
unsigned int EBO;
unsigned int GRASS_VAO;
unsigned int GRASS_VBO;
unsigned int FB_VAO;
unsigned int FB_VBO;

unsigned int FBO;
unsigned int FBO_TEX;
unsigned int FBO_RBO;

unsigned int SKY_VAO;
unsigned int SKY_VBO;

unsigned int MIR_VAO;

unsigned int UBO;

unsigned int TEST_VAO;

unsigned int SHADOW_FBO;
unsigned int SHADOW_TEX;

unsigned int texture_grass;
unsigned int texture_sky;

glm::vec3 cameraPos(0.0f,0.0f,3.0f);
glm::vec3 cameraFront(0.0f,0.0f,-1.0f);
glm::vec3 up(0.0f,1.0f,0.0f);
glm::vec3 mirrorPos(10.0f,10.0f,10.0f);
glm::vec3 testPos(-10.0f, 10.0f, 10.f);
glm::vec3 lightPos[2] = 
{
    glm::vec3(2.0f,4.0f,0.0f),
    glm::vec3(0.0f,4.0f,-2.0f)
};

glm::mat4 model;

Shader *shader = nullptr;
Shader *lightShader = nullptr;
Shader *lightOutlineShader = nullptr;
Shader *grassShader = nullptr;
Shader *frameBufferShader = nullptr;
Shader *skyBoxShader = nullptr;
Shader *mirrorShader = nullptr;
Shader *testShader = nullptr;
Shader *shadowShader = nullptr;
Camera *camera = nullptr;

glm::mat4 lightSpace;

void callback(GLFWwindow *window,int w,int h)
{
    UNUSED(window);
    glViewport(0,0,w,h);
    camera->setAspectRatio((float)w / (float)h);
    screen_width = w;
    screen_height = h;
    delFrameBuffer();
    genFrameBuffer(w,h);
    return;
}

void mouse_callback(GLFWwindow *window,double xpos,double ypos)
{
    UNUSED(window);
    static double sensitivity = 0.05f;
    static double lastx = xpos;
    static double lasty = ypos;
    static double flag = true;
    if(flag)
    {
        flag = false;
    }

    else
    {
        float xoffset = xpos - lastx;
        float yoffset = lasty - ypos;
        lastx = xpos;
        lasty = ypos;
        yaw += xoffset * sensitivity;
        pitch += yoffset * sensitivity;
        if(pitch > 89.0)
        {
            pitch = 89.0;
        }
        if(pitch < -89.0)
        {
            pitch = -89.0;
        }
        glm::vec3 front;
        float p = glm::radians(pitch);
        float y = glm::radians(yaw);
        front.x = cos(p) * cos(y);
        front.y = sin(p);
        front.z = cos(p) * sin(y);
        cameraFront = glm::normalize(front);
    }
    return;
}

void scroll_callback(GLFWwindow *window,double xoffset,double yoffset)
{
    UNUSED(window);
    UNUSED(xoffset);
    fov -= yoffset;
    if(fov < 1.0f)
    {
        fov = 1.0f;
    }
    if(fov > 85.0f)
    {
        fov = 85.0f;
    }
    camera->setFov(fov);
    return;
}

void escape(GLFWwindow *window)
{
    if(glfwGetKey(window,GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window,true);
    }
    return;
}

void move(GLFWwindow *window)
{   
    float len = std::sqrt(1.0 - std::pow(cameraFront.y,2.0));
    float x = cameraFront.x / len * moveStep;
    float z = cameraFront.z / len * moveStep;
    if(glfwGetKey(window,GLFW_KEY_W) == GLFW_PRESS)
    {
        cameraPos.x += x;
        cameraPos.z += z;
    }

    if(glfwGetKey(window,GLFW_KEY_S) == GLFW_PRESS)
    {
        cameraPos.x += -x;
        cameraPos.z += -z;
    }

    if(glfwGetKey(window,GLFW_KEY_A) == GLFW_PRESS)
    {
        cameraPos.x += z;
        cameraPos.z += -x;
    }

    if(glfwGetKey(window,GLFW_KEY_D) == GLFW_PRESS)
    {
        cameraPos.x += -z;
        cameraPos.z += x;
    }

    if(glfwGetKey(window,GLFW_KEY_SPACE) == GLFW_PRESS)
    {
        cameraPos.y += moveStep;
    }

    if(glfwGetKey(window,GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    {
        cameraPos.y += -moveStep;
    }
    return;
}

bool loadImage(unsigned int &texture,const std::string &path,bool filp = false,int internalF = GL_RGBA,int F = GL_RGBA)
{
    static int w,h,nrc;
    static unsigned char *data;
    glGenTextures(1,&texture);
    glBindTexture(GL_TEXTURE_2D,texture);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    stbi_set_flip_vertically_on_load(filp);
    data = stbi_load(path.c_str(),&w,&h,&nrc,0);
    if(!data)
    {
        return false;
    }
    glTexImage2D(GL_TEXTURE_2D,0,internalF,w,h,0,F,GL_UNSIGNED_BYTE,data);
    stbi_image_free(data);
    return true;
}

void drawBlock()
{
    shader->use();
    shader->setVec3("viewPos",cameraPos);
    shader->setMat4("view",camera->getView());
    shader->setMat4("project",camera->getProject());
    shader->setInt("shadowTex",6);
    shader->setMat4("lightSpace",lightSpace);
    glActiveTexture(GL_TEXTURE6);
    glBindTexture(GL_TEXTURE_2D,SHADOW_TEX);
    glBindVertexArray(VAO);
    for(int i = 0;i < 10;i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model,cubes[i]);
        shader->setMat4("model",model);
        glDrawArrays(GL_TRIANGLES,0,36);
    }
    glBindVertexArray(0);
}

void drawLight()
{
    lightShader->use();
    lightShader->uniformBlockBinding("Matrices",0);

    glBindVertexArray(lightVAO);
    for(int i = 0;i < 2;i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model,lightPos[i]);
        model = glm::scale(model,glm::vec3(0.95));
        lightShader->setMat4("model",model);
        glDrawArrays(GL_TRIANGLES,0,36);
    }
    glBindVertexArray(0);
}

void initGrass()
{
    static bool flag = true;
    if(!flag)
    {
        return;
    }
    flag = false;
    grassShader = new Shader(grassV,grassF);
    glActiveTexture(GL_TEXTURE2);
    if(!loadImage(texture_grass,grass_textureP,true))
    {
        std::cout << "load image fail " << std::endl;
        return;
    }
    grassShader->use();
    grassShader->setInt("grass_texture",2);

    const int amount = 10000;
    glm::mat4 modelMatrix[amount];
    for(int i = 0;i < amount;i++)
    {
        int x = i % 100;
        int z = i / 100;
        modelMatrix[i] = glm::mat4(1.0);
        modelMatrix[i] = glm::translate(modelMatrix[i],glm::vec3((float)x, 0.0, (float)z));
    }

    glGenVertexArrays(1,&GRASS_VAO);
    glBindVertexArray(GRASS_VAO);
    glGenBuffers(1,&GRASS_VBO);
    glBindBuffer(GL_ARRAY_BUFFER,GRASS_VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(grass_vertices),grass_vertices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,5 * sizeof(float),(void*)0);
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,5 * sizeof(float),(void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    unsigned int MAT_VBO;
    glGenBuffers(1,&MAT_VBO);
    glBindBuffer(GL_ARRAY_BUFFER,MAT_VBO);
    glBufferData(GL_ARRAY_BUFFER,amount * sizeof(glm::mat4),modelMatrix,GL_STATIC_DRAW);
    glVertexAttribPointer(2,4,GL_FLOAT,GL_FALSE,4 * sizeof(glm::vec4),(void*)0);
    glVertexAttribPointer(3,4,GL_FLOAT,GL_FALSE,4 * sizeof(glm::vec4),(void*)(sizeof(glm::vec4)));
    glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE,4 * sizeof(glm::vec4),(void*)(2 * sizeof(glm::vec4)));
    glVertexAttribPointer(5,4,GL_FLOAT,GL_FALSE,4 * sizeof(glm::vec4),(void*)(3 * sizeof(glm::vec4)));
    glEnableVertexAttribArray(2);
    glEnableVertexAttribArray(3);
    glEnableVertexAttribArray(4);
    glEnableVertexAttribArray(5);

    glVertexAttribDivisor(2,1);
    glVertexAttribDivisor(3,1);
    glVertexAttribDivisor(4,1);
    glVertexAttribDivisor(5,1);

    glBindVertexArray(0);
    return;
}

void drawGrass()
{
    glBindVertexArray(GRASS_VAO);
    grassShader->use();
    grassShader->setMat4("view",camera->getView());
    grassShader->setMat4("project",camera->getProject());
    glDrawArraysInstanced(GL_TRIANGLES,0,12,10000);
    //glDrawArrays(GL_TRIANGLES,0,12);
    
    glBindVertexArray(0);
    return;
}

void genFrameBuffer(int w,int h)
{
    static bool flag = true;
    if(flag)
    {
        flag = false;
        glGenVertexArrays(1,&FB_VAO);
        glBindVertexArray(FB_VAO);
        glGenBuffers(1,&FB_VBO);
        glBindBuffer(GL_ARRAY_BUFFER,FB_VBO);
        glBufferData(GL_ARRAY_BUFFER,sizeof(frameBuffer_vertices),frameBuffer_vertices,GL_STATIC_DRAW);
        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,5 * sizeof(float),(void*)0);
        glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,5 * sizeof(float),(void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER,0);
    }
    
    glGenFramebuffers(1,&FBO);
    glBindFramebuffer(GL_FRAMEBUFFER,FBO);

    glGenTextures(1,&FBO_TEX);
    glActiveTexture(FREE_TEXTURE);
    glBindTexture(GL_TEXTURE_2D,FBO_TEX);
    //glBindTexture(GL_TEXTURE_2D_MULTISAMPLE,FBO_TEX);

    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,NULL);
    //glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE,4,GL_RGB,w,h,GL_TRUE);

    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,FBO_TEX,0);
    //glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D_MULTISAMPLE,FBO_TEX,0);
    
    glBindTexture(GL_TEXTURE_2D,0);

    glGenRenderbuffers(1,&FBO_RBO);
    glBindRenderbuffer(GL_RENDERBUFFER,FBO_RBO);
    glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH24_STENCIL8,w,h);
    //glRenderbufferStorageMultisample(GL_RENDERBUFFER,4,GL_DEPTH24_STENCIL8,w,h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_STENCIL_ATTACHMENT,GL_RENDERBUFFER,FBO_RBO);
    glBindRenderbuffer(GL_RENDERBUFFER,0);

    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "frame buffer is not complete when genFrameBuffer " << std::endl; 
    }
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    return;
}

void delFrameBuffer()
{
    glDeleteTextures(1,&FBO_TEX);
    glDeleteRenderbuffers(1,&FBO_RBO);
    glDeleteFramebuffers(1,&FBO);
    return;
}

void drawFrameBuffer()
{
    frameBufferShader->use();
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D,FBO_TEX);
    glBindVertexArray(FB_VAO);
    glDrawArrays(GL_TRIANGLES,0,6);
    glBindVertexArray(0);
    return;
}

void initSkyBox()
{
    skyBoxShader = new Shader(skyBoxV,skyBoxF);
    skyBoxShader->use();
    skyBoxShader->setInt("skybox",4);
    glGenTextures(1,&texture_sky);
    glBindTexture(GL_TEXTURE_CUBE_MAP,texture_sky);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_R,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    stbi_set_flip_vertically_on_load(false);
    int w,h,nrc;
    unsigned char *data;
    for(unsigned int i = 0;i < 6;i++)
    {
        data = stbi_load(skyBoxFaces[i].c_str(),&w,&h,&nrc,0);
        if(data)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,0,GL_RGB,w,h,0,GL_RGB,GL_UNSIGNED_BYTE,data);
        }

        else
        {
            std::cout << "load sky box failed " << std::endl;
        }
        stbi_image_free(data);
    }
    glBindTexture(GL_TEXTURE_CUBE_MAP,0);
    
    glGenVertexArrays(1,&SKY_VAO);
    glBindVertexArray(SKY_VAO);
    glGenBuffers(1,&SKY_VBO);
    glBindBuffer(GL_ARRAY_BUFFER,SKY_VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(skyboxVertices),skyboxVertices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);
    return;
}

void drawSkyBox()
{
    skyBoxShader->use();
    skyBoxShader->setMat4("view",glm::mat4(glm::mat3(camera->getView())));
    skyBoxShader->setMat4("project",camera->getProject());
    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_CUBE_MAP,texture_sky);
    glBindVertexArray(SKY_VAO);
    glDrawArrays(GL_TRIANGLES,0,36);
    glBindVertexArray(0);
    return;
}

void initMirror()
{
    mirrorShader = new Shader(mirrorV,mirrorF);
    mirrorShader->use();
    mirrorShader->setInt("skybox",4);
    mirrorShader->uniformBlockBinding("Matrices",0);
    glGenVertexArrays(1,&MIR_VAO);
    glBindVertexArray(MIR_VAO);
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);
    return;
}

void drawMirror()
{
    mirrorShader->use();
    model = glm::mat4(1.0f);
    model = glm::translate(model,mirrorPos);
    mirrorShader->setVec3("viewPos",cameraPos);
    mirrorShader->setMat4("model",model);
    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_CUBE_MAP,texture_sky);
    glBindVertexArray(MIR_VAO);
    glDrawArrays(GL_TRIANGLES,0,36);
    glBindVertexArray(0);
    return;
}

void initUBO()
{
    glGenBuffers(1,&UBO);
    glBindBuffer(GL_UNIFORM_BUFFER,UBO);
    glBufferData(GL_UNIFORM_BUFFER,2 * sizeof(glm::mat4),NULL,GL_STATIC_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER,0);
    glBindBufferRange(GL_UNIFORM_BUFFER,0,UBO,0,2 * sizeof(glm::mat4));
    return;
}

void updateUBO()
{
    glBindBuffer(GL_UNIFORM_BUFFER,UBO);
    glBufferSubData(GL_UNIFORM_BUFFER,0,sizeof(glm::mat4),glm::value_ptr(camera->getView()));
    glBufferSubData(GL_UNIFORM_BUFFER,sizeof(glm::mat4),sizeof(glm::mat4),glm::value_ptr(camera->getProject()));
    glBindBuffer(GL_UNIFORM_BUFFER,0);
    return;
}

void initTest()
{
    testShader = new Shader(testV,testF,testG);
    glGenVertexArrays(1,&TEST_VAO);
    glBindVertexArray(TEST_VAO);
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);
    return;
}

void drawTest()
{
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    testShader->use();
    model = glm::mat4(1.0);
    model = glm::translate(model,mirrorPos);
    testShader->setMat4("model",model);
    testShader->setMat4("view",camera->getView());
    testShader->setMat4("project",camera->getProject());
    testShader->setFloat("time",(float)glfwGetTime());
    glBindVertexArray(TEST_VAO);
    glDrawArrays(GL_TRIANGLES,0,36);
    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    return;
}

void initShadow()
{
    shadowShader = new Shader(shadowV,shadowF);
    shadowShader->use();
    glm::mat4 project = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, 1.0f, 15.0f);
    glm::mat4 view = glm::lookAt(
        glm::vec3(-2.0f, 2.0f, -4.0f),
        glm::vec3(0.0f, 1.0f, -2.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    lightSpace = project * view;
    shadowShader->setMat4("lightSpace",lightSpace);
    glActiveTexture(FREE_TEXTURE);
    glGenFramebuffers(1,&SHADOW_FBO);
    glBindFramebuffer(GL_FRAMEBUFFER,SHADOW_FBO);
    glGenTextures(1,&SHADOW_TEX);
    glBindTexture(GL_TEXTURE_2D,SHADOW_TEX);
    glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT,screen_width,screen_height,0,GL_DEPTH_COMPONENT,GL_FLOAT,NULL);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_BORDER);
    float border[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D,GL_TEXTURE_BORDER_COLOR,border);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,SHADOW_TEX,0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "frame buffer is not complete when initShadow " << std::endl; 
    }
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    return;
}

void drawShadow()//绘制深度缓冲贴图
{
    glEnable(GL_DEPTH_TEST);
    shadowShader->use();
    glBindFramebuffer(GL_FRAMEBUFFER,SHADOW_FBO);
    glClear(GL_DEPTH_BUFFER_BIT);
    glBindVertexArray(VAO);
    for(int i = 0;i < 10;i++)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model,cubes[i]);
        shadowShader->setMat4("model",model);
        glDrawArrays(GL_TRIANGLES,0,36);
    }
    glBindVertexArray(0);
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    glDisable(GL_DEPTH_TEST);
    return;
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(screen_width,screen_height,"hellow world",NULL,NULL);
    if(!window)
    {
        cout << "window created fail" << endl;
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_DISABLED);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        cout << "glad load fail" << endl;
        return -1;
    }
    shader = new Shader(vertexShaderPath,fragmentShaderPath);
    lightShader = new Shader(lightV,lightF);
    lightOutlineShader = new Shader(lightV,lightFout);
    frameBufferShader = new Shader(frameBufferV,frameBufferF);
    glfwSetFramebufferSizeCallback(window,callback);
    glfwSetCursorPosCallback(window,mouse_callback);
    glfwSetScrollCallback(window,scroll_callback);

    glGenVertexArrays(1,&VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1,&VBO);
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)(3 * sizeof(float)));
    glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    glGenVertexArrays(1,&lightVAO);
    glBindVertexArray(lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    shader->use();
    shader->setVec3("lightColor",glm::vec3(1.0f,1.0f,1.0f));

    shader->setVec3("dirLight.direction",glm::vec3(-1.0f,-1.0f,-1.0f));
    shader->setVec3("dirLight.ambient",glm::vec3(0.2f,0.2f,0.2f));
    shader->setVec3("dirLight.diffuse",glm::vec3(0.4f,0.4f,0.4f));
    shader->setVec3("dirLight.specular",glm::vec3(1.0f,1.0f,1.0f));

    shader->setVec3("pointLight[0].position",lightPos[0]);
    shader->setVec3("pointLight[0].direction",glm::vec3(0.0f,-1.0f,0.0f));
    shader->setVec3("pointLight[0].ambient",glm::vec3(0.2f,0.2f,0.2f));
    shader->setVec3("pointLight[0].diffuse",glm::vec3(0.5f,0.5f,0.5f));
    shader->setVec3("pointLight[0].specular",glm::vec3(1.0f,1.0f,1.0f));
    shader->setFloat("pointLight[0].a",0.032f);
    shader->setFloat("pointLight[0].b",0.09f);
    shader->setFloat("pointLight[0].c",1.0f);
    shader->setFloat("pointLight[0].cutOff",glm::cos(glm::radians(12.5f)));
    shader->setFloat("pointLight[0].outCutOff",glm::cos(glm::radians(17.5f)));

    shader->setVec3("pointLight[1].position",lightPos[1]);
    shader->setVec3("pointLight[1].direction",glm::vec3(0.0f,-1.0f,0.0f));
    shader->setVec3("pointLight[1].ambient",glm::vec3(0.2f,0.2f,0.2f));
    shader->setVec3("pointLight[1].diffuse",glm::vec3(0.5f,0.5f,0.5f));
    shader->setVec3("pointLight[1].specular",glm::vec3(1.0f,1.0f,1.0f));
    shader->setFloat("pointLight[1].a",0.032f);
    shader->setFloat("pointLight[1].b",0.09f);
    shader->setFloat("pointLight[1].c",1.0f);
    shader->setFloat("pointLight[1].cutOff",glm::cos(glm::radians(12.5f)));
    shader->setFloat("pointLight[1].outCutOff",glm::cos(glm::radians(17.5f)));
    shader->setInt("material.diffuse[0]",0);
    shader->setInt("material.specular[0]",1);
    shader->setFloat("material.shininess",32.0f);
    shader->setMat4("model",glm::translate(glm::mat4(1.0f),glm::vec3(0.0f,0.0f,0.0f)));

    frameBufferShader->use();
    frameBufferShader->setInt("frameBuffer",3);

    unsigned int texture1,texture2;
    glActiveTexture(GL_TEXTURE0);
    if(!loadImage(texture1,textureP1))
    {
        std::cout << "loadImage fail " << std::endl;
    }

    glActiveTexture(GL_TEXTURE1);
    if(!loadImage(texture2,textureP2))
    {
        std::cout << "loadImage fail " << std::endl;
    }
    camera = new Camera(up);
    camera->setFar(100.0f);
    camera->setNear(0.1f);
    camera->setFov(fov);
    camera->setAspectRatio((float)screen_width / (float)screen_height);
    //glEnable(GL_BLEND);
    glDepthFunc(GL_LEQUAL);
    //glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    //initGrass();
    initSkyBox();
    //initMirror();
    initUBO();
    //initTest();
    initShadow();
    genFrameBuffer(screen_width,screen_height);

    while(!glfwWindowShouldClose(window))
    {   
        drawShadow();
        glBindFramebuffer(GL_FRAMEBUFFER,FBO);
        glEnable(GL_CULL_FACE);
        glEnable(GL_DEPTH_TEST);
        glClearColor(0.2f,0.3f,0.3f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        escape(window);
        move(window);
        camera->setPos(cameraPos);
        camera->setTarget(cameraPos + cameraFront);
        camera->update();
        updateUBO();

        drawBlock();

        drawLight();
        
        //glDisable(GL_CULL_FACE);
        //drawGrass();
        //glEnable(GL_CULL_FACE);
        //drawMirror();
        drawSkyBox();
        //drawTest();

        glBindFramebuffer(GL_FRAMEBUFFER,0);
        glDisable(GL_DEPTH_TEST);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        drawFrameBuffer();

        glfwSwapBuffers(window);
        glfwPollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    glfwTerminate();
    return 0;
}