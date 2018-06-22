#version 330 core

struct Material{
	vec4 color;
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

out vec4 fragColor;

//Prototype Functions
vec3 CalculateDirectionalLighting(DirectionalLight directionalLight, vec3 viewDir, vec3 normal);
vec3 CalculatePointLighting(PointLight pointLight,vec3 fragPos, vec3 viewDir,vec3 normal);

void main(){
	if(isLit){ 
		vec3 norm = normalize(vertNormal); 
		vec3 viewDir = normalize(viewPos - vertPos);
		
		vec4 result;
		
		for(int i = 0; i < 32; i++){
			result += CalculatePointLighting(pointLights[i], vertPos, viewDir, norm); 
		}
		
		for(int j = 0; j < 32; j++){
			result += CalculateDirectionalLighting(directionalLights[j], viewDir, norm);
		}

		fragColor = vec4(result, 1.0);
	}else{
		fragColor = material.color;
	}
}

vec3 CalculateDirectionalLighting(DirectionalLight directionalLight, vec3 viewDir, vec3 normal){
	vec3 lightDir = normalize(-directionalLight.direction);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // combine results
    vec4 ambient  = directionalLight.ambient  * material.color;
    vec4 diffuse  = directionalLight.diffuse  * diff * material.color;
    vec4 specular = directionalLight.specular * spec * material.color;
    return (ambient + diffuse + specular);
}
vec3 CalculatePointLighting(PointLight pointLight,vec3 fragPos, vec3 viewDir,vec3 normal){
    vec3 lightDir = normalize(pointLight.position - fragPos);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // attenuation
    float distance    = length(pointLight.position - fragPos);
    float attenuation = 1.0 / (pointLight.constant + pointLight.linear * distance + 
  			     pointLight.quadratic * (distance * distance));    
    // combine results
    vec4 ambient  = pointLight.ambient  * material.color
    vec4 diffuse  = pointLight.diffuse  * diff * material.color
    vec4 specular = pointLight.specular * spec * material.color
    ambient  *= attenuation;
    diffuse  *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}