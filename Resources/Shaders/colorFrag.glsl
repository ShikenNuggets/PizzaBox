#version 330 core

#include "_shared.glsl"

in vec3 vertPos;
in vec3 vertNormal;
in vec2 texCoords;
in float visiblility;

uniform ColorMaterial material;
uniform vec3 viewPos;

//Base Light in the event no lighting is there
uniform vec4 BaseAmbient;
//Array of each Light type 
uniform PointLight pointLights[8];
uniform DirectionalLight directionalLights[8];
uniform SpotLight spotLights[8];
//Number of each light in the game
uniform int NumPntLight;
uniform int NumDirLight;
uniform int NumSPLight;

out vec4 fragColor;

uniform vec4 fogColor;

void main(){
	vec3 norm = normalize(vertNormal); 
	vec3 viewDir = normalize(viewPos - vertPos);
	
	//vec4 color = vec4(texture(material.color, texCoords));
	//vec4 color = material.color;
	vec4 totalLight = BaseAmbient;
	
	//Cacualte Point Lighting
	for(int i = 0; i < NumPntLight; i++){
		totalLight += Lighting(pointLights[i], material, vertPos, viewDir, norm); 
	}
	//Cacualte Directional Lighting
	for(int j = 0; j < NumDirLight; j++){
		totalLight += Lighting(directionalLights[j], material, vertPos, viewDir, norm);
	} 
	//Cacualte Spot Lighting
	for(int l = 0; l < NumSPLight; l++){
		totalLight += Lighting(spotLights[l], material, vertPos, viewDir, norm);
	} 

	fragColor = mix(fogColor, totalLight, visiblility);
}