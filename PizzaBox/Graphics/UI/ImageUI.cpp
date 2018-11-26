#include "ImageUI.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Math/Matrix.h"

using namespace PizzaBox;

ImageUI::ImageUI(std::string name_,  std::string textureName_, const Rect& rect_, float transparency_, Script* obj) : UIElement(name_, rect_, obj), transparency(transparency_), textureResource(textureName_){
}

ImageUI::~ImageUI(){
}

bool ImageUI::Initialize(){
	ScreenCoordinate size = RenderEngine::ScreenSize();
	float x = size.x * rect.x;
	float y = size.y * rect.y;
	float width = size.x * rect.w;
	float height = size.y * rect.h;

	textureShader = ResourceManager::LoadResource<Shader>("UITextureShader");
	if(textureShader == nullptr){
		Debug::LogError("Could not load texture shader!");
		return false;
	}

	texture = ResourceManager::LoadResource<Texture>(textureResource);
	if(texture == nullptr){
		Debug::LogError("Texture " + textureResource + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	//Configure VAO/VBO for texture quads
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 6 * 4, NULL, GL_DYNAMIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0); //Unbinds the buffer
	glBindVertexArray(0); // Disable the VBO
	glEnableVertexAttribArray(0); // Disable the VAO

	return true;
}

void ImageUI::Destroy(){
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);

	if(texture != nullptr){
		ResourceManager::UnloadResource(textureResource);
		texture = nullptr;
	}

	if(textureShader != nullptr){
		ResourceManager::UnloadResource("UITextureShader");
		textureShader = nullptr;
	}
}

void ImageUI::Render(){
	// Update VBO for each character
	Vector4 vertices[6] = {
		Vector4(rect.x/2,				(rect.y/2) + rect.h,	0.0f, 0.0f),
		Vector4(rect.x/2,				rect.y/2,				0.0f, 1.0f),
		Vector4((rect.x/2) + rect.w,	rect.y/2,				1.0f, 1.0f),

		Vector4(rect.x/2,				(rect.y/2) + rect.h,	0.0f, 0.0f),
		Vector4((rect.x/2) + rect.w,	rect.y/2,				1.0f, 1.0f),
		Vector4((rect.x/2) + rect.w,	(rect.y/2) + rect.h,	1.0f, 0.0f)
	};

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // Be sure to use glBufferSubData and not glBufferData
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	//Activate corresponding render state	
	textureShader->Use();
	//This really isn't the best solution but it works for now
	textureShader->BindMatrix4("projection", Matrix4::Orthographic(0.0f, static_cast<float>(1.0f), 0.0f, static_cast<float>(1.0f)));
	textureShader->BindTexture(GL_TEXTURE0, texture->TextureID());
	textureShader->BindFloat("transparency", transparency);
	glBindVertexArray(VAO);

	// Render quad
	glDrawArrays(GL_TRIANGLES, 0, 6);

	textureShader->BindTexture(GL_TEXTURE0, 0);
	glBindVertexArray(0);
}

void ImageUI::OnClick() {
	// Run pointer
	if (script == nullptr) {
		//Debug::Log("Null Script");
	}
	if (script != nullptr) {
		//Debug::Log("Clicky Click");
		script->OnUI(UIEvent::OnClick);
	}
}
void ImageUI::OnRelease() {
	if (script == nullptr) {
		//Debug::Log("Null Script");
	}
	if (script != nullptr) {
		//Debug::Log("Release");
		script->OnUI(UIEvent::OnRelease);
	}
}