#include "ButtonUI.h"

#include <rttr/registration.h>

#include "Graphics/RenderEngine.h"
#include "Resource/ResourceManager.h"
#include "Tools/Debug.h"

using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<ButtonUI>("ButtonUI")
		.constructor<std::string>()
		.constructor<std::string, const Rect&>()
		.constructor<std::string, const Rect&, std::string, float>()
		.constructor<std::string, const Rect&, std::string, float, Script*>()
		.method("Initialize", &ButtonUI::Initialize)
		.method("Destroy", &ButtonUI::Destroy)
		.method("Render", &ButtonUI::Render);
}
#pragma warning( pop )

ButtonUI::ButtonUI(const std::string& name_, const Rect& rect_, const std::string& image_, float transparency_, Script* script_) : UIElement(name_, rect_, script_), transparency(transparency_), image(image_), texture(nullptr), shader(nullptr), vao(), vbo(GL_ARRAY_BUFFER){
	projectionUniform = nullptr;
	transparencyUniform = nullptr;
}

ButtonUI::ButtonUI(const std::string& name_, const std::function<void(PizzaBox::UIEvent)>& function_, const Rect& rect_, const std::string& image_, float transparency_) : UIElement(name_, rect_, function_), transparency(transparency_), image(image_), texture(nullptr), shader(nullptr), vao(), vbo(GL_ARRAY_BUFFER){
	projectionUniform = nullptr;
	transparencyUniform = nullptr;
}

ButtonUI::~ButtonUI(){
}

bool ButtonUI::Initialize(){
	shader = ResourceManager::LoadResource<Shader>("UITextureShader");
	if(shader == nullptr){
		Debug::LogError("Could not load [UITextureShader] shader!");
		return false;
	}

	texture = ResourceManager::LoadResource<Texture>(image);
	if(texture == nullptr){
		Debug::LogError("Texture [" + image + "] could not be loaded!", __FILE__, __LINE__);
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

void ButtonUI::Destroy(){
	if(projectionUniform != nullptr){
		delete projectionUniform;
		projectionUniform = nullptr;
	}

	if(transparencyUniform != nullptr){
		delete transparencyUniform;
		transparencyUniform = nullptr;
	}

	if(texture != nullptr){
		ResourceManager::UnloadResource(image);
		texture = nullptr;
	}

	if(shader != nullptr){
		ResourceManager::UnloadResource("UITextureShader");
		shader = nullptr;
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

	vbo.Bind();
	vbo.SetBufferSubData(0, sizeof(vertices), vertices);
	vbo.Unbind();

	//Activate corresponding render state	
	shader->Use();
	//This really isn't the best solution but it works for now
	shader->BindMatrix4(*projectionUniform, Matrix4::Orthographic(0.0f, static_cast<float>(1.0f), 0.0f, static_cast<float>(1.0f)));
	shader->BindTexture(GL_TEXTURE0, texture->TextureID());
	shader->BindFloat(*transparencyUniform, transparency);
	vao.Bind();

	//Render quad
	glDrawArrays(GL_TRIANGLES, 0, 6);

	shader->BindTexture(GL_TEXTURE0, 0);
	vao.Unbind();
}