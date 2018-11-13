#version 330 core

in vec4 vVertex;
in vec4 vNormal;
in vec2 vTexture;

out vec3 vertPos;
out vec3 vertNormal;
out vec2 texCoords; 
 
uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;
uniform mat3 normalMatrix; 
uniform sampler3D noiseTexture;
uniform float offsetMult;
uniform float speedMult;
uniform float time;

void main(){
	texCoords = vTexture;
	
	vertNormal = (normalMatrix * vNormal.xyz); //Rotate the normal to the correct orientation 
	
	mat4 modelViewMatrix = viewMatrix * modelMatrix; 
	
	vertPos = vec3((modelMatrix * vVertex));
	
	vec3 noiseVec = normalize(vec3(texture(noiseTexture,vNormal.xyz + time / speedMult)));
	vec3 offset = vNormal.xyz * dot(vertNormal,normalize(noiseVec)) /offsetMult ;
	
	gl_Position =  projectionMatrix * modelViewMatrix * (vVertex + (vec4(offset,1.0)));
}