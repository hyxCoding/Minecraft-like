#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoords;

uniform mat4 project;
uniform mat4 view;
uniform vec3 model;

out vec2 TexCoords;

void main()
{
    gl_Position = project * view * vec4(aPos + model, 1.0);
    TexCoords = aTexCoords;
}
