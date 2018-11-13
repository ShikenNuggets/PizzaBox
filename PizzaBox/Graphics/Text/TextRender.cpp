#include "TextRender.h"

#include "../../Resource/ResourceManager.h"
#include "FontEngine.h"
#include "../../Math/Matrix.h"
#include "../RenderEngine.h"

using namespace PizzaBox;

TextRender::TextRender(const std::string fontResource_, const std::string text_, const float scale_, const Color color_) : Component(), fontResource(fontResource_), text(text_), scale(scale_), color(color_), font(nullptr), textShader(nullptr), vao(), vbo(GL_ARRAY_BUFFER){
	_ASSERT(!fontResource.empty());
}

TextRender::~TextRender(){
}

bool TextRender::Initialize(GameObject* go_){
	_ASSERT(go_ != nullptr);
	gameObject = go_;

	textShader = ResourceManager::LoadResource<Shader>("TextShader");
	if(textShader == nullptr){
		Debug::LogError("Could not load shader!");
		return false;
	}

	font = ResourceManager::LoadResource<Font>(fontResource);
	if(font == nullptr){
		Debug::LogError("Could not load font!");
		return false;
	}

	// Configure VAO/VBO for texture quads
	//glGenVertexArrays(1, &vao);
	//glGenBuffers(1, &vbo);

	//glBindVertexArray(vao);
	//glBindBuffer(GL_ARRAY_BUFFER, vbo);
	vao.Bind();
	vbo.Bind();

	//glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
	//glEnableVertexAttribArray(0);
	//glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);
	//glBindBuffer(GL_ARRAY_BUFFER, 0);
	//glBindVertexArray(0);
	vbo.SetBufferData(sizeof(GLfloat) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
	vao.SetupVertexAttribute(0, 4, 4 * sizeof(GLfloat), (GLvoid*)(0));
	vbo.Unbind();
	vao.Bind();

	RenderEngine::RegisterTextRender(this);
	return true;
}

void TextRender::Destroy(){
	RenderEngine::UnregisterTextRender(this);

	if(font != nullptr){
		ResourceManager::UnloadResource(fontResource);
		font = nullptr;
	}

	if(textShader != nullptr){
		ResourceManager::UnloadResource("TextShader");
		textShader = nullptr;
	}
}

std::string TextRender::GetText(){
	return text;
}

float TextRender::GetScale(){
	return scale;
}

Color TextRender::GetColor(){
	return color;
}

void TextRender::SetText(const std::string text_){
	text = text_;
}

void TextRender::SetScale(const float scale_){
	scale = scale_;
}

void TextRender::SetColor(const Color& color_){
	color = color_;
}

void TextRender::Render(Camera* camera_){
	float x = gameObject->GetTransform()->GetPosition().x;
	float y = gameObject->GetTransform()->GetPosition().y;

	//Activate corresponding render state	
	textShader->Use();
	glUniform3fv(glGetUniformLocation(textShader->Program(), "textColor"), 1, color);

	//This really isn't the best solution but it works for now
	ScreenCoordinate ss = RenderEngine::ScreenSize();
	Matrix4 projection = Matrix4::Orthographic(0.0f, static_cast<float>(ss.x), 0.0f, static_cast<float>(ss.y));
	glUniformMatrix4fv(glGetUniformLocation(textShader->Program(), "projection"), 1, GL_FALSE, projection);

	glActiveTexture(GL_TEXTURE0);
	//glBindVertexArray(vao);
	vao.Bind();

	//Iterate through all characters in text
	for(char c : text){
		FontCharacter ch = font->Characters().at(c);

		GLfloat xpos = x + ch.offset.x * scale;
		GLfloat ypos = y - (ch.size.y - ch.offset.y) * scale;

		GLfloat w = ch.size.x * scale;
		GLfloat h = ch.size.y * scale;
		// Update VBO for each character
		GLfloat vertices[6][4] = {
			{ xpos,     ypos + h,   0.0, 0.0 },            
			{ xpos,     ypos,       0.0, 1.0 },
			{ xpos + w, ypos,       1.0, 1.0 },

			{ xpos,     ypos + h,   0.0, 0.0 },
			{ xpos + w, ypos,       1.0, 1.0 },
			{ xpos + w, ypos + h,   1.0, 0.0 }           
		};
		// Render glyph texture over quad
		glBindTexture(GL_TEXTURE_2D, ch.textureID);
		// Update content of VBO memory
		//glBindBuffer(GL_ARRAY_BUFFER, vbo);
		//glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // Be sure to use glBufferSubData and not glBufferData
		vbo.Bind();
		vbo.SetBufferSubData(0, 6 * 4 * sizeof(GLfloat), vertices);
		
		//glBindBuffer(GL_ARRAY_BUFFER, 0);
		vbo.Unbind();

		// Render quad
		glDrawArrays(GL_TRIANGLES, 0, 6);
		// Now advance cursors for next glyph (note that advance is number of 1/64 pixels)
		x += (ch.next >> 6) * scale; // Bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))
	}
	//glBindVertexArray(0);
	vao.Unbind();
	glBindTexture(GL_TEXTURE_2D, 0);
}