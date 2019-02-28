#include "ImageUI.h"

#include <rttr/registration.h>

#include "Resource/ResourceManager.h" 
#include "Math/Matrix.h"

using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<ImageUI>("ImageUI")
		.constructor<std::string, std::string>()
		.constructor<std::string, std::string, const Rect&>()
		.constructor<std::string, std::string, const Rect&, float>()
		.constructor<std::string, std::string, const Rect&, float, Script*>()
		.method("Initialize", &ImageUI::Initialize)
		.method("Destroy", &ImageUI::Destroy)
		.method("Render", &ImageUI::Render)
		.method("OnClick", &ImageUI::OnClick)
		.method("OnRelease", &ImageUI::OnRelease)
		.method("SetTransparency", &ImageUI::SetTransparency);
}
#pragma warning( pop )

ImageUI::ImageUI(std::string name_,  std::string textureName_, const Rect& rect_, float transparency_, Script* obj) : UIElement(name_, rect_, obj), transparency(transparency_), textureResource(textureName_), texture(nullptr), textureShader(nullptr), vao(), vbo(GL_ARRAY_BUFFER){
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
	vao.Bind();
	vbo.Bind();

	vbo.SetBufferData(sizeof(GLfloat) * 6 * 4, nullptr, GL_STATIC_DRAW);
	vao.SetupVertexAttribute(0, 4, 4 * sizeof(GLfloat), 0);

	vbo.Unbind();
	vao.Unbind();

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
	// Update VBO for each character
	Vector4 vertices[6] = {
		Vector4(rect.x,             rect.y + rect.h,	0.0f, 0.0f),
		Vector4(rect.x,				rect.y,				0.0f, 1.0f),
		Vector4(rect.x + rect.w,	rect.y,				1.0f, 1.0f),

		Vector4(rect.x,             rect.y + rect.h,	0.0f, 0.0f),
		Vector4(rect.x + rect.w,	rect.y,				1.0f, 1.0f),
		Vector4(rect.x + rect.w,    rect.y + rect.h,	1.0f, 0.0f)
	};

	vbo.Bind();
	vbo.SetBufferSubData(0, sizeof(vertices), vertices);
	vbo.Unbind();

	//Activate corresponding render state	
	textureShader->Use();
	//This really isn't the best solution but it works for now
	textureShader->BindMatrix4("projection", Matrix4::Orthographic(0.0f, static_cast<float>(1.0f), 0.0f, static_cast<float>(1.0f)));
	textureShader->BindTexture(GL_TEXTURE0, texture->TextureID());
	textureShader->BindFloat("transparency", transparency);
	vao.Bind();

	// Render quad
	glDrawArrays(GL_TRIANGLES, 0, 6);

	textureShader->BindTexture(GL_TEXTURE0, 0);
	vao.Unbind();
}

void ImageUI::OnClick(){ 
	if(script != nullptr){ 
		script->OnUI(UIEvent::OnClick);
	}
}

void ImageUI::OnRelease(){
	if(script != nullptr){ 
		script->OnUI(UIEvent::OnRelease);
	}
}

void ImageUI::SetTransparency(float transparency_){
	if(transparency_ > 1.0f){
		transparency = 1.0f;
	}else if(transparency_ < 0.0f){
		transparency = 0.0f;
	}else{
		transparency = transparency_;
	}
}