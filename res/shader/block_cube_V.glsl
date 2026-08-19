#version 330 core

layout (location = 0) in vec3 aPos;

out vec3 TexCoords;

uniform vec3 model;
uniform mat4 project;
uniform mat4 view;

void main()
{
    gl_Position = (project * view * vec4(aPos + model, 1.0));
    TexCoords = aPos;
}

