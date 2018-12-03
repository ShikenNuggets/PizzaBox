#include "ButtonUI.h"
#include "../../Tools/Debug.h"
#include "../RenderEngine.h"
#include "../../Resource/ResourceManager.h"

using namespace PizzaBox;

ButtonUI::ButtonUI(std::string name_, Rect rect_, std::string image_, float transparency_, Script* obj) : UIElement(name_, rect_, obj), transparency(transparency_), text(""), image(image_), texture(nullptr), textureShader(nullptr), VAO(0), VBO(0){
}

ButtonUI::~ButtonUI(){
}

bool ButtonUI::Initialize(){
	ScreenCoordinate size = RenderEngine::ScreenSize();
	float x = size.x * rect.x;
	float y = size.y * rect.y;
	float width = size.x * rect.w;
	float height = size.y * rect.h;

	textureShader = ResourceManager::LoadResource<Shader>("UITextureShader");
	if (textureShader == nullptr) {
		Debug::LogError("Could not load texture shader!");
		return false;
	}
	texture = ResourceManager::LoadResource<Texture>(image);
	if (texture == nullptr) {
		Debug::LogError("Texture " + image + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	float vertices[] = {
		//positions      //texCoords
		-1.0f,  1.0f,	  0.0f, 1.0f,
		-1.0f, -1.0f,	  0.0f, 0.0f,
		1.0f, -1.0f,	  1.0f, 0.0f,
		-1.0f,  1.0f,     0.0f, 1.0f,
		1.0f, -1.0f,     1.0f, 0.0f,
		1.0f,  1.0f,     1.0f, 1.0f
	};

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

void ButtonUI::Destroy(){
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);

	if (texture != nullptr) {
		ResourceManager::UnloadResource(image);
		texture = nullptr;
	}

	if (textureShader != nullptr) {
		ResourceManager::UnloadResource("UITextureShader");
		textureShader = nullptr;
	}
}

void ButtonUI::Render(){
	// Update VBO for each character
	Vector4 vertices[6] = {
		Vector4(rect.x,             rect.y + rect.h,	0.0f, 0.0f),
		Vector4(rect.x,				rect.y,				0.0f, 1.0f),
		Vector4(rect.x + rect.w,	rect.y,				1.0f, 1.0f),

		Vector4(rect.x,             rect.y + rect.h,	0.0f, 0.0f),
		Vector4(rect.x + rect.w,	rect.y,				1.0f, 1.0f),
		Vector4(rect.x + rect.w,    rect.y + rect.h,	1.0f, 0.0f)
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

void ButtonUI::OnClick() { 
	if (script != nullptr) { 
		script->OnUI(UIEvent::OnClick);
	}
}
void ButtonUI::OnRelease() { 
	if (script != nullptr) { 
		script->OnUI(UIEvent::OnRelease);
	}
}