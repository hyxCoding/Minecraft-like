#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include <list>
#include "shader.hpp"
#include "camera.hpp"
#include "blockManager.hpp"
#include "textureLoader.hpp"
#include "skybox.hpp"
#include "crosshair.hpp"
#include "collisionBox.hpp"
#include "model.hpp"
#include "entity/entityManager.hpp"
#include "entity/player.hpp"

#define UNUSED(x) ((void*)(&x))

const std::vector<std::string> skyBoxFaces = 
{
    "../../res/skyBox/skybox1/right.jpg",
    "../../res/skyBox/skybox1/left.jpg",
    "../../res/skyBox/skybox1/top.jpg",
    "../../res/skyBox/skybox1/bottom.jpg",
    "../../res/skyBox/skybox1/front.jpg",
    "../../res/skyBox/skybox1/back.jpg"
};//右左上下前后

const std::vector<std::string> logFaces =
{
"../../res/texture/log_oak.png",
"../../res/texture/log_oak.png",
"../../res/texture/log_oak_top.png",
"../../res/texture/log_oak_top.png",
"../../res/texture/log_oak.png",
"../../res/texture/log_oak.png"
};

const std::string stone_path = "../../res/texture/stone.png";
const std::string planks_oak_path = "../../res/texture/planks_oak.png";
const std::string cobblestone_path = "../../res/texture/cobblestone.png";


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


float moveStep = 0.1f;
float pitch = 0.0f;
float yaw = 270.0f;
float fov = 45.0;


int screen_width = 800;
int screen_height = 600;

bool cur_isCubeMap;

unsigned int stone_texture;
unsigned int log_texture;
unsigned int planks_oak_texture;
unsigned int cobblestone_texture;
unsigned int cur_texture;

glm::vec3 playerPos(0.0f, 0.0f, 3.0f);
glm::vec3 cameraOffset(0.0f,0.5f,0.0f);
glm::vec3 cameraFront(0.0f,0.0f,-1.0f);
glm::vec3 up(0.0f,1.0f,0.0f);

std::list<glm::vec3> stone_pos;

glm::mat4 model;

Camera *camera = nullptr;
SkyBox* skybox = nullptr;
Crosshair* crosshair = nullptr;
CollisionBox* playerBox = nullptr;
Player* player = nullptr;

float GetDeltaTime() {
    static auto lastTime = std::chrono::high_resolution_clock::now();
    auto currentTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> delta = currentTime - lastTime;
    lastTime = currentTime;
    return delta.count(); 
}

int GetFrameDeltaTime() {
    static auto lastTime = std::chrono::high_resolution_clock::now();
    auto currentTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> delta = currentTime - lastTime;
    lastTime = currentTime;
    
    return (int)(delta.count() * 1000.0f); 
}

void callback(GLFWwindow *window,int w,int h)
{
    UNUSED(window);
    glViewport(0,0,w,h);
    camera->setAspectRatio((float)w / (float)h);
    crosshair->setAspectRatio((float)w / (float)h);
    screen_width = w;
    screen_height = h;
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
    player->getCamera()->setFront(cameraFront);
    return;
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    UNUSED(window);
    UNUSED(mods);
    
    if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        Block *block = BlockManager::instance()->rayCast(camera->getRay(),camera->getPos());
        if(block)
        {
            block->destroy();
        }
    }

    if(button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
    {   
        glm::vec3 out;
        Block *block = BlockManager::instance()->rayCast(camera->getRay(),camera->getPos(),&out);
        if(block)
        {   
            float a = 0.0f;
            int index = -1;
            glm::vec3 scale = block->box().XYZ() / 2.0f;
            glm::vec3 diff = out - block->pos();
            for(int i = 0;i < 3;i++)
            {
                if(std::fabs(diff[i]) / scale[i] > a)
                {
                    a = std::fabs(diff[i]) / scale[i];
                    index = i;
                }
            }

            glm::vec3 pos = block->pos();
            pos[index] += diff[index] > 0.0f ? 1.0f : -1.0f;
            if(Block::prePlaceTest(pos,*playerBox,player->getPos()))
            {
                BlockManager::instance()->create(pos,cur_texture,cur_isCubeMap);    
            }
        }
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
    float x = cameraFront.x / len * moveStep * 50.0f;
    float z = cameraFront.z / len * moveStep * 50.0f;
    btVector3 v = player->getRigidBody()->getLinearVelocity();
    v[0] = v[2] = 0.0f;
    if(glfwGetKey(window,GLFW_KEY_W) == GLFW_PRESS)
    {
        v[0] = x;
        v[2] = z;
    }

    if(glfwGetKey(window,GLFW_KEY_S) == GLFW_PRESS)
    {
        v[0] = -x;
        v[2] = -z;
    }

    if(glfwGetKey(window,GLFW_KEY_A) == GLFW_PRESS)
    {
        v[0] = z;
        v[2] = -x;
    }

    if(glfwGetKey(window,GLFW_KEY_D) == GLFW_PRESS)
    {
        v[0] = -z;
        v[2] = x;
    }

    if(glfwGetKey(window,GLFW_KEY_SPACE) == GLFW_PRESS)
    {
        if(player->isGrounded())
        {
            v[1] = 5.0f;
        }
    }

    if(glfwGetKey(window,GLFW_KEY_F) == GLFW_PRESS)
    {
        btVector3 pv =  player->getRigidBody()->getLinearVelocity();
        std::cout << pv.x() << " , " << pv.y() << " , " << pv.z() << std::endl;

        if(player->isGrounded())
        {
            std::cout << "player isGrounded" << std::endl;
        }
        else
        {
            std::cout << "player not isGrounded" << std::endl;
        }
    }

    if(glfwGetKey(window,GLFW_KEY_1) == GLFW_PRESS)
    {
        cur_texture = log_texture;
        cur_isCubeMap = true;
    }
    
    if(glfwGetKey(window,GLFW_KEY_2) == GLFW_PRESS)
    {
        cur_texture = stone_texture;
        cur_isCubeMap = false;
    }

    if(glfwGetKey(window,GLFW_KEY_3) == GLFW_PRESS)
    {
        cur_texture = planks_oak_texture;
        cur_isCubeMap = false;
    }

    if(glfwGetKey(window,GLFW_KEY_4) == GLFW_PRESS)
    {
        cur_texture = cobblestone_texture;
        cur_isCubeMap = false;
    }

    player->getRigidBody()->setLinearVelocity(v);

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
        std::cerr << "window created fail" << std::endl;
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window,GLFW_CURSOR,GLFW_CURSOR_DISABLED);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "glad load fail" << std::endl;
        return -1;
    }

    glfwSetFramebufferSizeCallback(window,callback);
    glfwSetCursorPosCallback(window,mouse_callback);
    glfwSetScrollCallback(window,scroll_callback);
    glfwSetMouseButtonCallback(window,mouseButtonCallback);

    camera = new Camera(up,cameraOffset);
    camera->setFar(100.0f);
    camera->setNear(0.1f);
    camera->setFov(fov);
    camera->setAspectRatio((float)screen_width / (float)screen_height);
    camera->setFront(cameraFront);

    stone_texture = TextureLoader::instance()->load_2D(stone_path);
    log_texture = TextureLoader::instance()->loadCubeMap(logFaces);
    planks_oak_texture = TextureLoader::instance()->load_2D(planks_oak_path,false);
    cobblestone_texture = TextureLoader::instance()->load_2D(cobblestone_path,false);

    stone_pos.clear();
    for(int i = -3;i <= 3;i++)//保证方块坐标的小数部分是0.5
    {
        for(int j = -3;j <= 3;j++)
        {
            BlockManager::instance()->create(glm::vec3(i + 0.5f,-3.5f,j + 0.5f),log_texture,true);
        }
    }
    skybox = new SkyBox(skyBoxFaces);
    crosshair = new Crosshair(glm::vec3(1.0f,1.0f,1.0f),screen_width / screen_height);
    playerBox = new CollisionBox(1.0f,2.0f,1.0f);

    cur_texture = log_texture;
    cur_isCubeMap = true;


    Model bee("D:/3D_Model/character-a/character-a.obj");
    Shader bee_shader("../../res/shader/entity_V.glsl","../../res/shader/entity_F.glsl");
    bee_shader.use();
    model = glm::mat4(1.0f);
    model = glm::translate(model,glm::vec3(5.0f,5.0f,5.0f));
    bee_shader.setMat4("model",model);

    player = EntityManager::instance()->create<Player>(0.0f,100.0f,1.0f,1.0f,1.0f,1.2f,
    playerPos,*playerBox,&bee,camera);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glDepthFunc(GL_LEQUAL);
    while(!glfwWindowShouldClose(window))
    {   
        glClearColor(0.2f,0.3f,0.3f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        escape(window);
        move(window);
        
        BlockManager::instance()->draw(*player->getCamera());
        EntityManager::instance()->update(GetDeltaTime());
        EntityManager::instance()->draw(*player->getCamera());
        glDisable(GL_CULL_FACE);
        skybox->draw(*player->getCamera());
        glEnable(GL_CULL_FACE);

        crosshair->draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds(std::max(0,16 - GetFrameDeltaTime())));
    }
    glfwTerminate();
    return 0;
}