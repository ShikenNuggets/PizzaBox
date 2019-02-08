#version 330 core
in vec3 aPos;
in vec3 aNormal;
in vec2 aTexCoords;

out vec2 TexCoords;
out vec3 FragPos;
out vec3 Normal;
out vec4 FragPosLightSpace;


uniform mat4 projection;
uniform mat4 view;
uniform mat4 lightSpaceMatrix;
uniform mat4 model;

void main() {
	FragPos = (model*vec4(aPos,1.0)).xyz;
    TexCoords = aTexCoords;
	Normal = transpose(inverse(mat3(model))) * aNormal;
	FragPosLightSpace = lightSpaceMatrix * vec4(FragPos,1.0);
    gl_Position = projection * view * model * vec4(aPos,1.0);
}  