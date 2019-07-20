#include "SkyBox.h"

#include "Core/Time.h"
#include "Graphics/RenderEngine.h"
#include "Math/Matrix.h"
#include "Resource/ResourceManager.h"

using namespace PizzaBox;

SkyBox::SkyBox(const std::string& skyboxFile_, float size_, float rotateSpeed_, float blendSpeed_,const std::string& shaderName_) : Sky(shaderName_, size_, rotateSpeed_), blendSpeed(blendSpeed_){
}

SkyBox::~SkyBox(){
}

bool SkyBox::Initialize(){
	shader = ResourceManager::LoadResource<Shader>(shaderName);
	if(shader == nullptr){
		Debug::LogError("Could not load shader " + shaderName + "!", __FILE__, __LINE__);
		return false;
	}

	SkyBoxResource* texture = ResourceManager::LoadResource<SkyBoxResource>(currentTexture);
	if(texture == nullptr){
		Debug::LogError("Could not load SkyboxResource " + currentTexture + "!", __FILE__, __LINE__);
		return false;
	}   
	
	textureMap[currentTexture] = texture;
	vao.Bind();
	vbo.Bind();

	vbo.SetBufferData(sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
	vao.SetupVertexAttribute(0, 3, 3 * sizeof(float), (GLvoid*)(0));

	vbo.Unbind();
	vao.Unbind();
	 
	return true;
}

void SkyBox::Destroy(){ 

	for (auto& texture : textureMap) {
		ResourceManager::UnloadResource(texture.first);
		delete texture.second;
		texture.second = nullptr;

	}

	if(shader != nullptr){
		ResourceManager::UnloadResource(shaderName);
		shader = nullptr;
	}
}

GLuint SkyBox::GetSkyboxTexture(){
	//
	
	return textureMap[currentTexture]->TextureID();
}

void SkyBox::Render(Camera* camera_){ 
	glDepthFunc(GL_LEQUAL);
	shader->Use();
	   
	Matrix4 viewMatrix = Matrix4(Matrix3(camera_->GetViewMatrix()));
	//Handles rotation
	rotation += rotateSpeed * Time::DeltaTime();
	viewMatrix *= Matrix4::Rotate(rotation, Vector3(0.0f, 1.0f, 0.0f));

	//Handles Scale 
	if(camera_->GetRenderMode() == Camera::RenderMode::Orthographic && size > 20.0f){
		SetSize(20.0f);
	}else if(camera_->GetRenderMode() == Camera::RenderMode::Perspective && size < 1000.0f){
		SetSize(1000.0f);
	} 

	Matrix4 scaleMatrix = Matrix4::Identity() * Matrix4::Scale(Vector3(size, size, size));
	

	shader->BindMatrix4("scaleMatrix", scaleMatrix);
	shader->BindMatrix4("projectionMatrix", camera_->GetProjectionMatrix());
	shader->BindMatrix4("viewMatrix", viewMatrix);
	

	shader->BindColor("fogColor", RenderEngine::GetFog().GetFogColor());
	shader->BindInt("useFog", useFog);
	shader->BindVector2("limits", limits);



	vao.Bind();
	glDrawArrays(GL_TRIANGLES, 0, 36); 
	vao.Unbind();
	shader->UnbindCubeMap(GL_TEXTURE0);

	glDepthFunc(GL_LESS);
}

void SkyBox::BindTexture() {
	bool hasChanged;
	time += Time::DeltaTime();
	if (time > blendSpeed) {
		time = 0.0f;
	}
	hasChanged = false;
	int texture1, texture2,textureChange;
	float blendFactor;
	if (time >= 0.0f && time < (blendSpeed / 4.0f)) {
		texture1 = textureMap[currentTexture]->TextureID();
		if (!hasChanged) {
			for (std::map<std::string, SkyBoxResource*>::iterator it = textureMap.begin(); it != textureMap.end(); ++it)
				textureChange = it->second->TextureID();
				hasChanged = true;
		}
		texture2 = textureChange;
		blendFactor = (time - 0.0f) / ((blendSpeed / 4.0f) - 0.0f);
	}
	else if (time >= (blendSpeed / 4.0f) && time < (blendSpeed / 2.0f)) {
		texture1 = textureChange;
		texture2 = textureMap[currentTexture]->TextureID();
		blendFactor = (time - (blendSpeed / 4.0f)) / ((blendSpeed / 2.0f) - (blendSpeed / 4.0f));
	}
	else if (time >= (blendSpeed / 2.0f) && time < (blendSpeed / 1.50f)) {
		texture1 = textureMap[currentTexture]->TextureID();
		texture2 = textureMap[currentTexture]->TextureID();
		blendFactor = (time - (blendSpeed / 2.0f)) / ((blendSpeed / 1.50f) - (blendSpeed / 2.0f));
	}
	else {
		texture1 = textureMap[currentTexture]->TextureID();
		hasChanged = false;
		texture2 = textureChange;
		blendFactor = (time - (blendSpeed / 1.50f)) / (blendSpeed - (blendSpeed / 1.50f));
	}
	shader->BindFloat("blendFactor", blendFactor);
	shader->BindCubeMap(GL_TEXTURE0, texture1);
	shader->BindInt("skybox1", 0);
	shader->BindCubeMap(GL_TEXTURE1, texture2);
	shader->BindInt("skybox2", 1);
}