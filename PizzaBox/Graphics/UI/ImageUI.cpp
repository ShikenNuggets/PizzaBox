#include "ImageUI.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Math/Matrix.h"

using namespace PizzaBox;

ImageUI::ImageUI(std::string name_, std::string textureName_, const Rect& rect_) : UIElement(name_, rect_), textureResource(textureName_){
}

ImageUI::~ImageUI(){
}

bool ImageUI::Initialize(){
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
	glGenBuffers(1, &VBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	return true;
}

void ImageUI::Destroy(){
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
	ScreenCoordinate size = RenderEngine::ScreenSize();
	float x = size.x * rect.x;
	float y = size.y * rect.y;
	float width = size.x * rect.w;
	float height = size.y * rect.h;

	//Activate corresponding render state	
	textureShader->Use();

	//This really isn't the best solution but it works for now
	textureShader->BindMatrix4("projection", Matrix4::Orthographic(0.0f, static_cast<float>(size.x), 0.0f, static_cast<float>(size.y)));

	glBindVertexArray(VAO);

	textureShader->BindTexture(GL_TEXTURE0, texture->TextureID());

	// Update VBO for each character
	GLfloat vertices[6][4] = {
		{ x,			y + height, 0.0, 0.0 },
		{ x,			y,			0.0, 1.0 },
		{ x + width,	y,			1.0, 1.0 },

		{ x,			y + height,	0.0, 0.0 },
		{ x + width,	y,			1.0, 1.0 },
		{ x + width,	y + height,	1.0, 0.0 }
	};

	// Update content of VBO memory
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // Be sure to use glBufferSubData and not glBufferData

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	// Render quad
	glDrawArrays(GL_TRIANGLES, 0, 6);

	textureShader->BindTexture(GL_TEXTURE0, 0);

	glBindVertexArray(0);
	glBindTexture(GL_TEXTURE_2D, 0);
}