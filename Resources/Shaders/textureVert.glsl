#version 330 core

in vec4 vVertex;
in vec4 vNormal;
in vec2 vTexture;

out vec3 vertPos;
out vec3 vertNormal;
out vec2 texCoords; 
out vec4 FragPosLightSpace;

uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;
uniform mat3 normalMatrix; 
uniform mat4 lightSpaceMatrix;

void main(){
	texCoords = vTexture;
	
	vertNormal = normalize(normalMatrix * vNormal.xyz); //Rotate the normal to the correct orientation 
	
	mat4 modelViewMatrix = viewMatrix * modelMatrix; 

	vertPos = vec3((modelMatrix * vVertex));
	FragPosLightSpace = lightSpaceMatrix * vec4(vertPos, 1.0);
	gl_Position =  projectionMatrix * modelViewMatrix * vVertex;
}