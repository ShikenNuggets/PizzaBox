#version 330 core

#include "_shared.glsl"

in vec3 vertPos;
in vec3 vertNormal;
in vec2 texCoords; 

uniform TextureMaterial material;  
uniform vec3 viewPos;
uniform sampler3D noiseTexture;
uniform float time;
uniform float speedMult;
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
uniform bool textureIsMoving;
uniform float resizeTexture;

out vec4 fragColor;


void main(){ 
	vec3 norm = normalize(vertNormal);
	vec3 viewDir = normalize(viewPos - vertPos);
	vec3 offSet= vec3(time,time,time);
	vec4 textured;
	if(textureIsMoving)
	textured = vec4(texture(material.diffuseMap, texCoords+(time/speedMult)));
	else if(!textureIsMoving)
	textured = vec4(texture(material.diffuseMap, texCoords));
	vec4 totalLight = BaseAmbient;
	
	for(int i = 0; i < NumPntLight; i++){
		totalLight += Lighting(pointLights[i], material, vertPos, viewDir, norm, texCoords, resizeTexture); 
	}
	
	for(int j = 0; j < NumDirLight; j++){
		totalLight += Lighting(directionalLights[j], material, vertPos, viewDir, norm, texCoords, resizeTexture);
	}
	
	for(int l = 0; l < NumSPLight; l++){
		totalLight += Lighting(spotLights[l], material, vertPos, viewDir, norm, texCoords, resizeTexture);
	}
	
	vec4 colorNew = vec4(0.7,0.1,0.0,1.0);
	
	//vec4 vertStuff= vec4(vertPos.x,vertPos.y,vertPos.z,1.0);
	vec4 perlinColor = texture(noiseTexture,(vertPos * 1.25),1.0);
	//texture3D(noiseTexture,(vertPos * 1.25)+ offSet);
	float intensityColor = abs(perlinColor.x - 0.25)+
						   abs(perlinColor.y - 0.125)+
						   abs(perlinColor.z - 0.0625)+
						   abs(perlinColor.w - 0.03125);
	//End Result


	fragColor = textured*totalLight;
}