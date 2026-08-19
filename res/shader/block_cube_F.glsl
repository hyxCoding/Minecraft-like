#version 330 core

in vec3 TexCoords;
out vec4 FragColor;
uniform samplerCube block_texture;

void main()
{
    FragColor = texture(block_texture,TexCoords);
}