#version 330 core

struct Material{
	sampler2D diffuseMap;
	sampler2D specularMap;
	float shininess;
};
struct PointLight{
	vec3 position;
	
    vec4 ambient;
    vec4 diffuse;
    vec4 specular;
	
	float constant;
    float linear;
    float quadratic;
	//--------------------
	float lightIntensity;
	vec4 lightColor;	
};
struct DirectionalLight{
	vec3 direction;
	
    vec4 ambient;
    vec4 diffuse;
    vec4 specular;
	//--------------------
	float lightIntensity;
	vec4 lightColor;
};
struct SpotLight{
	vec3 position;
	vec3 direction;
	
    vec4 ambient;
    vec4 diffuse;
    vec4 specular;	
	
	float constant;
    float linear;
    float quadratic;
	float cutOff;
	float outerCutOff;
	//--------------------
	float lightIntensity;
	vec4 lightColor;
};

in vec3 vertPos;
in vec3 vertNormal;
in vec2 texCoords; 
in vec4 FragPosLightSpace;

uniform Material material;  
uniform vec3 viewPos;
uniform sampler2D shadowMap;

//Base Light in the event no lighting is there
uniform vec4 BaseAmbient;
//Array of each Light type 
uniform PointLight pointLights[32];
uniform DirectionalLight directionalLights[32];
uniform SpotLight spotLights[32];
//Number of each light in the game
uniform int NumPntLight;
uniform int NumDirLight;
uniform int NumSPLight;
 
//Resize Texture Uniform
uniform float resizeTexture;
out vec4 fragColor;

//Prototype Functions
vec4 CalculatePointLighting(PointLight light, vec3 fragPos, vec3 viewDir,vec3 normal);	//Point
vec4 CalculateDirectionalLighting(DirectionalLight light, vec3 viewDir, vec3 normal); 	//Directional	
vec4 CalculateSpotLighting(SpotLight light, vec3 fragPos, vec3 viewDir,vec3 normal);	//Spot

float ShadowCalculation(vec4 fragPosLightSpace)
{	
	//perform perspective devide
	vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
	
	//transform to [0,1]
	projCoords = projCoords * 0.5 + 0.5;
	
	// get closest depth value from light's perspective (using [0,1] range fragPosLight as coords)
    float closestDepth = texture(shadowMap, projCoords.xy).r; 
    
	// get depth of current fragment from light's perspective
    float currentDepth = projCoords.z;
	vec3 normal = normalize(vertNormal);
	  
	vec3 lightDir = normalize(directionalLights[0].position - vertPos);
    float bias = max(0.05 * (1.0 - dot(normal, lightDir)), 0.005);
	
	//float bias = max(0.05 * (1.0 - dot(normal, directionalLights[0].direction)), 0.005);

	float shadow = 0.0;
	vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
   
   for(int x = -1; x <= 1; ++x){
		for(int y = -1; y <= 1; ++y){
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r; 
            shadow += currentDepth - bias > pcfDepth  ? 1.0 : 0.0;        
        }    
   }
    shadow /= 9.0;
	
	if(projCoords.z > 1.0)
    shadow = 0.0;
	
	
	return shadow;
}

void main(){ 
	vec3 norm = normalize(vertNormal);
	vec3 viewDir = normalize(viewPos - vertPos);
  
	
	vec4 totalLight = BaseAmbient;
	//Cacualte Point Lighting
	for(int i = 0; i < NumPntLight; i++){
		totalLight += CalculatePointLighting(pointLights[i], vertPos, viewDir, norm); 
	}
	//Cacualte Directional Lighting
	for(int j = 0; j < NumDirLight; j++){
		totalLight += CalculateDirectionalLighting(directionalLights[j], viewDir, norm);
	} 
	//Cacualte Spot Lighting
	for(int l = 0; l < NumSPLight; l++){
		totalLight += CalculateSpotLighting(spotLights[l], vertPos, viewDir, norm);
	} 

	//End Result
	fragColor = totalLight;
	
}

//Cacualte Point Lights
vec4 CalculatePointLighting(PointLight light, vec3 fragPos, vec3 viewDir, vec3 normal){
    vec3 lightDir = normalize(light.position - fragPos);
	// diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
	// specular shading
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
	// attenuation
    float distance    = length(light.position - fragPos); 
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
	// combine results
    vec4 ambient  = light.ambient  *          vec4(texture(material.diffuseMap, texCoords*resizeTexture));
    vec4 diffuse  = light.diffuse  *  diff *  vec4(texture(material.diffuseMap, texCoords*resizeTexture));
    vec4 specular = light.specular *  spec  *  vec4(texture(material.specularMap, texCoords*resizeTexture));
    ambient  *= attenuation * light.lightIntensity;	 
    diffuse  *= attenuation * light.lightIntensity;	 
    specular *= attenuation * light.lightIntensity;	 
    return (ambient + diffuse + specular) * light.lightColor ;
}

//Cacualte Directional Lights
vec4 CalculateDirectionalLighting(DirectionalLight light, vec3 viewDir, vec3 normal){
	vec3 lightDir = normalize(-light.direction);
	// diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
	// specular shading
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
	// combine results
    vec4 ambient  = light.ambient  * 		 vec4(texture(material.diffuseMap, texCoords*resizeTexture));
    vec4 diffuse  = light.diffuse  * diff *  vec4(texture(material.diffuseMap, texCoords*resizeTexture));
    vec4 specular = light.specular * spec *  vec4(texture(material.specularMap, texCoords*resizeTexture));
	ambient  *= light.lightIntensity;	 
    diffuse  *= light.lightIntensity;	 
    specular *= light.lightIntensity;	
	//shadows
	float shadow = ShadowCalculation(FragPosLightSpace);
	
    return (ambient + (1.0 - shadow) + diffuse + specular) * light.lightColor ; 
}

//Cacualte Spot Lights
vec4 CalculateSpotLighting(SpotLight light, vec3 fragPos, vec3 viewDir,vec3 normal){
	vec3 lightDir = normalize(light.position - fragPos);
	// diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
	// specular shading
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    // attenuation
    float distance = length(light.position - fragPos); 
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
    // spotlight intensity
    float theta = dot(lightDir, normalize(-light.direction)); 
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    // combine results
    vec4 ambient  = light.ambient  *          vec4(texture(material.diffuseMap, texCoords*resizeTexture));
    vec4 diffuse  = light.diffuse  * diff *   vec4(texture(material.diffuseMap, texCoords*resizeTexture));
    vec4 specular = light.specular * spec *   vec4(texture(material.specularMap, texCoords*resizeTexture));
    ambient  *= attenuation * intensity * light.lightIntensity;
    diffuse  *= attenuation * intensity * light.lightIntensity;
    specular *= attenuation * intensity * light.lightIntensity;
    return (ambient + diffuse + specular) * light.lightColor ;
}
 