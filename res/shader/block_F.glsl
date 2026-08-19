#version 330 core

in vec2 TexCoords;
out vec4 FragColor;
uniform sampler2D block_texture;

void main()
{
    FragColor = texture(block_texture,TexCoords);
}