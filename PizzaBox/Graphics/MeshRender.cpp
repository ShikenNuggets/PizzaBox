#include "MeshRender.h"

#include "RenderEngine.h"
#include "../Math/Matrix.h"
#include "../Tools/Debug.h"
#include "../Resource/ResourceManager.h"
#include "Color.h"
#include "Materials/TexturedMaterial.h"
#include "../Core/GameManager.h"

using namespace PizzaBox;

MeshRender::MeshRender(const std::string modelName_, MeshMaterial* material_) : Component(), modelName(modelName_), material(material_){
}

MeshRender::MeshRender(const std::string modelName_, const std::string textureName_) : Component(), modelName(modelName_){
	_ASSERT(!textureName_.empty());
	material = new TexturedMaterial(textureName_);
}

MeshRender::~MeshRender(){
}

bool MeshRender::Initialize(GameObject* go_){
	//Makes sure the GameObject is a valid pointer
	_ASSERT(go_ != nullptr);

	gameObject = go_;

	model = ResourceManager::LoadResource<Model>(modelName);
	if(model == nullptr){
		Debug::LogError("Model was not loaded correctly", __FILE__, __LINE__);
		return false;
	}

	if(material->Initialize() == false){
		Debug::LogError("Material could not be initialized!", __FILE__, __LINE__);
		return false;
	}

	return true;
}

void MeshRender::Destroy(){
	if(model != nullptr){
		ResourceManager::UnloadResource(modelName);
		model = nullptr;
	}

	if(material != nullptr){
		material->Destroy();
		delete material;
		material = nullptr;
	}

	gameObject = nullptr;
}

void MeshRender::Render(Camera* camera_, const std::vector <DirectionalLight*>& DirLight, const std::vector <PointLight*>& PointLight, const std::vector <SpotLight*>& SpotLight){
	//Make sure we're getting a valid Camera pointer
	_ASSERT(camera_ != nullptr);
	//Make sure we have a model to render
	_ASSERT(model != nullptr);
	//Make sure we have a material
	_ASSERT(material != nullptr);

	Matrix4 modelMatrix = gameObject->GetTransform()->GetTransformation();

	material->Render(camera_, modelMatrix, DirLight, PointLight, SpotLight);
	for(Mesh* mesh : model->meshList){
		mesh->Render();
	}
}

void MeshRender::SetMaterial(MeshMaterial* material_){
	//Must be a valid MeshMaterial pointer
	_ASSERT(material_ != nullptr);

	if(material != nullptr){
		material->Destroy();
		delete material;
		material = nullptr;
	}

	material = material_;
	if(material->Initialize() == false){
		Debug::DisplayFatalErrorMessage("Material Initialization Error", "New material could not be initialized!");
		GameManager::Stop();
	}
}

//void MeshRender::Render(Camera* camera){
//	//Make sure we're getting a valid Shader and Camera pointer
//	_ASSERT(camera != nullptr);
//	//Make sure we have a model to render
//	_ASSERT(model != nullptr);
//
//	Matrix4 modelMatrix = gameObject->GetTransform()->GetTransformation();
//	//Get the locations of the uniforms
//	GLuint projectionMatrixID = glGetUniformLocation(material->GetShader()->Program(), "projectionMatrix");
//	GLuint viewMatrixID = glGetUniformLocation(material->GetShader()->Program(), "viewMatrix");
//	GLuint modelMatrixID = glGetUniformLocation(material->GetShader()->Program(), "modelMatrix");
//	GLuint normalMatrixID = glGetUniformLocation(material->GetShader()->Program(), "normalMatrix");
//	//LIGHT
//	GLuint lightPosID = glGetUniformLocation(material->GetShader()->Program(), "light.position");
//	GLuint lightAmbientID = glGetUniformLocation(material->GetShader()->Program(), "light.ambient");
//	GLuint lightDiffuseID = glGetUniformLocation(material->GetShader()->Program(), "light.diffuse");
//	GLuint lightSpecularID = glGetUniformLocation(material->GetShader()->Program(), "light.specular");
//	//MATERIAL
//	GLuint materialShininessID = glGetUniformLocation(material->GetShader()->Program(), "material.shininess");
//
//	material->GetShader()->Use();
//
//	glUniformMatrix4fv(projectionMatrixID, 1, GL_FALSE, camera->GetProjectionMatrix());
//	glUniformMatrix4fv(viewMatrixID, 1, GL_FALSE, camera->GetViewMatrix());
//	Matrix3 normalMatrix = modelMatrix;
//	glUniformMatrix3fv(normalMatrixID, 1, GL_FALSE, normalMatrix);
//
//	glUniformMatrix4fv(modelMatrixID, 1, GL_FALSE, modelMatrix);
//
//	//Material
//	if(hasTexture){
//		glEnable(GL_TEXTURE_2D);
//		glActiveTexture(GL_TEXTURE0);
//		glBindTexture(GL_TEXTURE_2D, material->GetDiffuseMap()->TextureID());
//		glActiveTexture(GL_TEXTURE1);
//		glBindTexture(GL_TEXTURE_2D, material->GetSpecularMap()->TextureID());
//		glDisable(GL_TEXTURE_2D);
//
//		glUniform1fv(materialShininessID, 1, material->GetShininess());
//	}
//
//	//Light
//	Vector3 lightPos = Vector3(0.0f, 15.0f, 20.0f);
//	Color lightAmbient = Color(0.3f, 0.3f, 0.3f);
//	Color lightDiffuse = Color(0.8f, 0.8f, 0.8f);
//	Color lightSpecular = Color(1.0f, 1.0f, 1.0f);
//	glUniform3fv(lightPosID, 1, lightPos);
//	glUniform4fv(lightAmbientID, 1, lightAmbient);
//	glUniform4fv(lightDiffuseID, 1, lightDiffuse);
//	glUniform4fv(lightSpecularID, 1, lightSpecular);
//
//	for(Mesh* mesh : model->meshList){
//		mesh->Render();
//	}
//}