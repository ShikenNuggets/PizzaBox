#version 330 core
#define pi 3.1415926535897932384626433832795
in vec4 vVertex;
in vec4 vNormal;
in vec2 vTexture;

out vec3 vertPos;
out vec3 vertNormal;
out vec2 texCoords; 
out float visiblility;

uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;
uniform mat3 normalMatrix; 

uniform float x_sway;
uniform	float y_sway;
uniform	float z_sway;
uniform float time;
uniform float frequency;

const float density = 0.007; 	
const float gradient = 1.5; 

void main(){

	float phase = 2*pi*frequency*time;
	texCoords = vTexture;
	
	vec3 movement = vec3(
	x_sway * (1.0 - texCoords.y) * sin(vVertex.y + phase),
	y_sway * sin(vVertex.x + 1.0 * vVertex.z) * (1.0 - texCoords.y),
	z_sway * (cos(time) * (1.0 - texCoords.y)) * sin(vVertex.z + phase));
	
	vec4 grass_movement = vec4(
	vVertex.x + movement.x, 
	vVertex.y + movement.y,
	vVertex.z + movement.z + movement.x/5.0 + movement.y/2.0,
	1.0);
	
	
	vertNormal = normalize(normalMatrix * vNormal.xyz); //Rotate the normal to the correct orientation 
	
	mat4 modelViewMatrix = viewMatrix * modelMatrix; 

	vertPos = vec3((modelMatrix * vVertex));
	
	gl_Position =  projectionMatrix * modelViewMatrix * grass_movement;
	
	//Fog calculations
	vec4 positionRelativeToCam = viewMatrix * modelMatrix * vVertex;
	float distance = length(positionRelativeToCam.xyz);
	visiblility = exp(-pow((distance * density), gradient));
	visiblility = clamp(visiblility, 0.0, 1.0);
}