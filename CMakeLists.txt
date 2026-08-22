cmake_minimum_required(VERSION 3.10)
project(OpenGLProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 添加可执行文件
add_executable(OpenGLProject 
    src/main.cpp
    src/glad.c
    src/stb_image_wrapper.cpp
    src/shader.cpp
    src/camera.cpp
    src/mesh.cpp
    src/model.cpp
    src/block.cpp
    src/blockManager.cpp
    src/textureLoader.cpp
    src/skybox.cpp
    src/collisionBox.cpp
    src/crosshair.cpp
    src/entity/entity.cpp
    src/entity/entityManager.cpp
    src/entity/player.cpp
)

# 包含头文件路径
target_include_directories(OpenGLProject PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/Bullet
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# 链接 GLFW 静态库（直接指定 .a 文件路径）
target_link_libraries(OpenGLProject 
    ${CMAKE_SOURCE_DIR}/lib/libglfw3.a
    ${CMAKE_SOURCE_DIR}/lib/libassimp.dll.a
    ${CMAKE_SOURCE_DIR}/lib/libBulletDynamics.a
    ${CMAKE_SOURCE_DIR}/lib/libBulletCollision.a
    ${CMAKE_SOURCE_DIR}/lib/libLinearMath.a
    opengl32
    gdi32
    user32
)

# 设置输出目录
set_target_properties(OpenGLProject PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

target_compile_options(OpenGLProject PRIVATE -Wall -Wextra -g3)