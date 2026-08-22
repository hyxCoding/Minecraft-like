#version 330 core
#define MAX_TEXTURE 8
out vec4 FragColor;
in vec2 TexCoords;

struct Material
{
    sampler2D texture_diffuse[MAX_TEXTURE];
    sampler2D texture_specular[MAX_TEXTURE];
};
uniform Material material;

void main()
{
    FragColor = texture(material.texture_diffuse[0],TexCoords);
}