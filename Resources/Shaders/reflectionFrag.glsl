#version 330 core
out vec4 FragColor;

in vec3 vertPos;
in vec3 vertNormal;

uniform vec3 viewPos;
uniform samplerCube skybox;
uniform bool isReflective;
uniform float refractionIndex;
void main() {   
	vec3 R = vec3(0,0,0); 
    vec3 I = normalize(vertPos - viewPos);
	if(isReflective){
		R = reflect(I, normalize(vertNormal));
	}
	else if(!isReflective){
		float ratio = 1.00 / refractionIndex;
		R = refract(I, normalize(vertNormal), ratio);
    }
    FragColor = vec4(texture(skybox, R).rgb, 1.0);
}