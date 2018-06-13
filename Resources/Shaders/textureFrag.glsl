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
	vec3 position;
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
		//Ambient Lighting
		vec4 ambient = light.ambient * vec4(texture(material.diffuseMap, texCoords));

		//Diffuse Lighting
		vec3 norm = normalize(vertNormal);
		float diff = max(dot(vertNormal, lightDir), 0.0);
		vec4 diffuse = light.diffuse * diff * vec4(texture(material.diffuseMap, texCoords));

		//Specular Lighting, Blinn-Phong Style
		vec3 viewDir = normalize(viewPos - vertPos);
		vec3 halfwayDir = normalize(lightDir + viewDir);
        float spec = pow(max(dot(vertNormal, halfwayDir), 0.0), material.shininess);
		vec4 specular = light.specular * spec * vec4(texture(material.specularMap, texCoords));

		fragColor = ambient + diffuse + specular;
	}else{
		fragColor = vec4(texture(material.diffuseMap, texCoords));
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
    vec4 ambient  = directionalLight.ambient  * vec3(texture(material.diffuse, TexCoords));
    vec4 diffuse  = directionalLight.diffuse  * diff * vec3(texture(material.diffuse, TexCoords));
    vec4 specular = directionalLight.specular * spec * vec3(texture(material.specular, TexCoords));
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
    vec4 ambient  = pointLight.ambient  * vec3(texture(material.diffuse, TexCoords));
    vec4 diffuse  = pointLight.diffuse  * diff * vec3(texture(material.diffuse, TexCoords));
    vec4 specular = pointLight.specular * spec * vec3(texture(material.specular, TexCoords));
    ambient  *= attenuation;
    diffuse  *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}