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

in vec3 vertNormal;
in vec3 lightDir;

uniform Material material;
uniform Light light;
uniform bool isLit;

out vec4 fragColor;

void main(){
	if(isLit){
		//Ambient Lighting
		vec4 ambient = light.ambient * material.color;

		//Diffuse Lighting
		vec3 norm = normalize(vertNormal);
		float diff = max(dot(vertNormal, lightDir), 0.0);
		vec4 diffuse = light.diffuse * diff * material.color;

		//Specular Lighting
		vec3 reflectDir = reflect(-lightDir, vertNormal);
		float spec = pow(max(dot(vertNormal, reflectDir), 0.0), material.shininess);
		vec4 specular = light.specular * spec * material.color;

		fragColor = ambient + diffuse + specular;
	}else{
		fragColor = material.color;
	}
}