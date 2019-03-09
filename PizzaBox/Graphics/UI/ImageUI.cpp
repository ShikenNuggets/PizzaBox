#include "ImageUI.h"

#include <rttr/registration.h>

#include "Math/Math.h"
#include "Math/Matrix.h"
#include "Resource/ResourceManager.h" 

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
		.method("SetTransparency", &ImageUI::SetTransparency);
}
#pragma warning( pop )

ImageUI::ImageUI(const std::string& name_, const std::string& textureName_, const Rect& rect_, float transparency_, Script* script_) : UIElement(name_, rect_, script_), transparency(transparency_), textureName(textureName_), texture(nullptr), shader(nullptr), vao(), vbo(GL_ARRAY_BUFFER){
	projectionUniform = nullptr;
	transparencyUniform = nullptr;
}

ImageUI::ImageUI(const std::string& name_, const std::string& textureName_, const std::function<void(PizzaBox::UIEvent)>& function_, const Rect& rect_, float transparency_) : UIElement(name_, rect_, function_), transparency(transparency_), textureName(textureName_), texture(nullptr), shader(nullptr), vao(), vbo(GL_ARRAY_BUFFER){
	projectionUniform = nullptr;
	transparencyUniform = nullptr;
}

ImageUI::~ImageUI(){
}

bool ImageUI::Initialize(){  
	shader = ResourceManager::LoadResource<Shader>("UITextureShader");
	if(shader == nullptr){
		Debug::LogError("Could not load texture shader!");
		return false;
	}

	texture = ResourceManager::LoadResource<Texture>(textureName);
	if(texture == nullptr){
		Debug::LogError("Texture " + textureName + " could not be loaded!", __FILE__, __LINE__);
		return false;
	}

	//Configure VAO/VBO for texture quads
	vao.Bind();
	vbo.Bind();

	vbo.SetBufferData(sizeof(GLfloat) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);
	vao.SetupVertexAttribute(0, 4, 4 * sizeof(GLfloat), 0);

	vbo.Unbind();
	vao.Unbind();

	projectionUniform = new Uniform(shader, "projection");
	transparencyUniform = new Uniform(shader, "transparency");

	return true;
}

void ImageUI::Destroy(){
	if(projectionUniform != nullptr){
		delete projectionUniform;
		projectionUniform = nullptr;
	}

	if(transparencyUniform != nullptr){
		delete transparencyUniform;
		transparencyUniform = nullptr;
	}

	if(texture != nullptr){
		ResourceManager::UnloadResource(textureName);
		texture = nullptr;
	}

	if(shader != nullptr){
		ResourceManager::UnloadResource("UITextureShader");
		shader = nullptr;
	}
}

void ImageUI::Render(){
	//Update VBO for each character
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

	shader->Use();
	shader->BindMatrix4(*projectionUniform, Matrix4::Orthographic(0.0f, static_cast<float>(1.0f), 0.0f, static_cast<float>(1.0f)));
	shader->BindTexture(GL_TEXTURE0, texture->TextureID());
	shader->BindFloat(*transparencyUniform, transparency);
	vao.Bind();

	glDrawArrays(GL_TRIANGLES, 0, 6);

	shader->BindTexture(GL_TEXTURE0, 0);
	vao.Unbind();
}

void ImageUI::SetTransparency(float transparency_){
	transparency = Math::Clamp(0.0f, 1.0f, transparency_);
}