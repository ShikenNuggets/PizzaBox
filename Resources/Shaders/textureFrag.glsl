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
};
struct DirectionalLight{
	vec3 direction;
    vec4 ambient;
    vec4 diffuse;
    vec4 specular;
};

in vec3 vertPos;
in vec3 vertNormal;
in vec2 texCoords;
in vec3 lightDir;

uniform Material material; 
uniform bool isLit;
uniform vec3 viewPos;
uniform PointLight pointLights[32];
uniform DirectionalLight directionalLights[32];
uniform int NumLights;


out vec4 fragColor;

//Prototype Functions
vec4 CalculateDirectionalLighting(DirectionalLight light, vec3 viewDir, vec3 normal);
vec4 CalculatePointLighting(PointLight light, vec3 fragPos, vec3 viewDir,vec3 normal);

void main(){
	if(isLit){
		
		vec3 norm = normalize(vertNormal);
		vec3 viewDir = normalize(viewPos - vertPos);
		
		//Regular Lighting
		//Ambient Lighting
		vec4 ambient = directionalLights[0].ambient * vec4(texture(material.diffuseMap, texCoords));
		//Diffuse Lighting
		float diff = max(dot(vertNormal, lightDir), 0.0);
		vec4 diffuse = directionalLights[0].diffuse * diff * vec4(texture(material.diffuseMap, texCoords));
		//Specular Lighting, Blinn-Phong Style
		vec3 halfwayDir = normalize(lightDir + viewDir);
        float spec = pow(max(dot(vertNormal, halfwayDir), 0.0), material.shininess);
		vec4 specular = directionalLights[0].specular * spec * vec4(texture(material.specularMap, texCoords));
		
		fragColor = ambient + diffuse + specular;
		//Attepmt at multiple lighting 
		/*
		vec4 result = vec4(0.0, 0.0, 0.0, 0.0);
		
		for(int i = 0; i < 0; i++){
			result += CalculatePointLighting(pointLights[i], vertPos, viewDir, norm); 
		}
		
		for(int j = 0; j < 1; j++){
			result += CalculateDirectionalLighting(directionalLights[j], viewDir, norm);
		} 
		fragColor = result;
		*/
	}else{
		fragColor = vec4(texture(material.diffuseMap, texCoords));
	}
}

vec4 CalculateDirectionalLighting(DirectionalLight light, vec3 viewDir, vec3 normal){
	vec3 lightDir = normalize(-light.direction);
	// diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
	// specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
	// combine results
    vec4 ambient  = light.ambient * 		   vec4(texture(material.diffuseMap, texCoords));
    vec4 diffuse  = light.diffuse * diff *  vec4(texture(material.diffuseMap, texCoords));
    vec4 specular = light.specular * spec * vec4(texture(material.specularMap, texCoords));
    return (ambient + diffuse + specular); 
}
vec4 CalculatePointLighting(PointLight light, vec3 fragPos, vec3 viewDir, vec3 normal){
    vec3 lightDir = normalize(light.position - fragPos);
	// diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
	// specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
	// attenuation
    float distance    = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
	// combine results
    vec4 ambient  = light.ambient *         vec4(texture(material.diffuseMap, texCoords));
    vec4 diffuse  = light.diffuse * diff *  vec4(texture(material.diffuseMap, texCoords));
    vec4 specular = light.specular * spec * vec4(texture(material.specularMap, texCoords));
    ambient  *= attenuation;
    diffuse  *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}