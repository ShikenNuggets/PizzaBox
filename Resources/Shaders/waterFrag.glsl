#version 330 core

#include "_shared.glsl"

in vec3 vertPos;
in vec3 vertNormal;
in vec2 texCoords;
in float visiblility;

uniform TextureMaterial material;
uniform vec3 viewPos;
uniform float resizeTexture;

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

uniform float transparency;
uniform vec2 flowDirection;
out vec4 fragColor;

vec2 TrueTextureCoords;
uniform vec4 fogColor;

void main(){
	vec3 norm = normalize(vertNormal);
	vec3 viewDir = normalize(viewPos - vertPos);
	
	TrueTextureCoords = vec2(texCoords.x, texCoords.y) + flowDirection;
	vec4 totalLight = BaseAmbient;
	
	for(int i = 0; i < NumPntLight; i++){
		totalLight += Lighting(pointLights[i], material, vertPos, viewDir, norm, TrueTextureCoords, resizeTexture); 
	}
	
	for(int j = 0; j < NumDirLight; j++){
		totalLight += Lighting(directionalLights[j], material, vertPos, viewDir, norm, TrueTextureCoords, resizeTexture);
	}
	
	for(int l = 0; l < NumSPLight; l++){
		totalLight += Lighting(spotLights[l], material, vertPos, viewDir, norm, TrueTextureCoords, resizeTexture);
	}
	
	totalLight.w = transparency;
	
	//End Result
	fragColor = mix(fogColor, totalLight, visiblility);
}