#version 330 core

in vec4 vVertex;
in vec3 vNormal;
in vec2 vTexCoords;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec4 FragPosLightSpace;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
uniform mat4 lightSpaceMatrix;
 
void main(){ 
	FragPos = vec3(model * vVertex);
    Normal = transpose(inverse(mat3(model))) * vNormal;
    TexCoords = vTexCoords;
    FragPosLightSpace = lightSpaceMatrix * vec4(FragPos, 1.0);
    gl_Position = projection * view * model * vVertex;
}