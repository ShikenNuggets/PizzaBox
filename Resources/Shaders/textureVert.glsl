#version 330 core

in vec4 vVertex;
in vec4 vNormal;
in vec2 vTexture;

out vec3 vertPos;
out vec3 vertNormal;
out vec2 texCoords; 
out vec4 shadowCoords;
out vec3 viewPos_;

uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;
uniform mat3 normalMatrix; 
uniform mat4 lightSpaceMatrix;
uniform vec3 viewPos;

const float shadowDistance = 150.0;
const float transitionDistance = 10.0;

void main(){
	texCoords = vTexture;
	
	vertNormal = normalize(normalMatrix * vNormal.xyz); //Rotate the normal to the correct orientation 
	
	mat4 modelViewMatrix = viewMatrix * modelMatrix; 
	
	viewPos_ = viewPos;
	
	vertPos = vec3((modelMatrix * vVertex));
	
	shadowCoords = lightSpaceMatrix * vec4(vertPos,1.0);
	
	//float distance = length(viewMatrix * vec4(vertPos,1.0));
	//distance = distance - (shadowDistance - transitionDistance);
	//distance = distance / transitionDistance;
	//shadowCoords.w = clamp(1.0 - distance, 0.0, 1.0);
	
	gl_Position =  projectionMatrix * modelViewMatrix * vVertex;
}