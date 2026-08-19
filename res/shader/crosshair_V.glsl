#version 330 core

layout (location = 0) in vec2 aPos;
uniform float size;
uniform float aspectRatio;

void main()
{
    gl_Position = vec4(aPos * size * vec2(1.0, aspectRatio) * 0.2, 0.0, 1.0);
}