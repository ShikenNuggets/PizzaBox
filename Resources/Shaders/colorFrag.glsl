#version 330 core

struct Material{
	vec4 color;
	float shininess;
};

struct Light{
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
uniform Light light;
uniform bool isLit;
uniform vec3 viewPos;

out vec4 fragColor;

void main(){
	if(isLit){
		//Ambient Lighting
		vec4 ambient = light.ambient * material.color;

		//Diffuse Lighting
		vec3 norm = normalize(vertNormal);
		float diff = max(dot(vertNormal, lightDir), 0.0);
		vec4 diffuse = light.diffuse * diff * material.color;

		//Specular Lighting, Blinn-Phong Style
		vec3 viewDir = normalize(viewPos - vertPos);
		vec3 halfwayDir = normalize(lightDir + viewDir);
        float spec = pow(max(dot(vertNormal, halfwayDir), 0.0), material.shininess);
		vec4 specular = light.specular * spec * material.color;

		fragColor = ambient + diffuse + specular;
	}else{
		fragColor = material.color;
	}
}