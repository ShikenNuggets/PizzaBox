#include "TextUI.h"

#include "../../Resource/ResourceManager.h"
#include "../RenderEngine.h"
#include "../../Math/Matrix.h"

using namespace PizzaBox;

TextUI::TextUI(std::string name_, const Rect& rect_, std::string text_, std::string fontName_, Color color_) : UIElement(name_, rect_), text(text_), fontName(fontName_), font(nullptr), color(color_){
}

TextUI::~TextUI(){
}

bool TextUI::Initialize(){
	textShader = ResourceManager::LoadResource<Shader>("TextShader");
	if(textShader == nullptr){
		Debug::LogError("Could not load text shader!");
		return false;
	}

	font = ResourceManager::LoadResource<Font>(fontName);
	if(font == nullptr){
		Debug::LogError("Font " + fontName + " could not be loaded!", __FILE__, __LINE__);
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

void TextUI::Destroy(){
	if(font != nullptr){
		ResourceManager::UnloadResource(fontName);
		font = nullptr;
	}

	if(textShader != nullptr){
		ResourceManager::UnloadResource("TextShader");
		textShader = nullptr;
	}
}

void TextUI::Render(){
	ScreenCoordinate size = RenderEngine::ScreenSize();
	float x = size.x * rect.x;
	float y = size.y * rect.y;
	float width = size.x * rect.w;
	float height = size.y * rect.h;

	//Activate corresponding render state	
	textShader->Use();
	glUniform3fv(glGetUniformLocation(textShader->Program(), "textColor"), 1, color);

	//This really isn't the best solution but it works for now
	Matrix4 projection = Matrix4::Orthographic(0.0f, static_cast<float>(size.x), 0.0f, static_cast<float>(size.y));
	glUniformMatrix4fv(glGetUniformLocation(textShader->Program(), "projection"), 1, GL_FALSE, projection);

	glActiveTexture(GL_TEXTURE0);
	glBindVertexArray(VAO);

	//Iterate through all characters in text
	for(char c : text){
		FontCharacter ch = font->Characters().at(c);

		GLfloat xpos = x + ch.offset.x * width;
		GLfloat ypos = y - (ch.size.y - ch.offset.y) * height;

		GLfloat w = ch.size.x * width;
		GLfloat h = ch.size.y * height;
		// Update VBO for each character
		GLfloat vertices[6][4] = {
			{ xpos,     ypos + h,   0.0, 0.0 },
			{ xpos,     ypos,       0.0, 1.0 },
			{ xpos + w, ypos,       1.0, 1.0 },

			{ xpos,     ypos + h,   0.0, 0.0 },
			{ xpos + w, ypos,       1.0, 1.0 },
			{ xpos + w, ypos + h,   1.0, 0.0 }
		};

		//Don't bind the texture if it's a space, for some reason doing so causes OpenGL warnings
		if(c != 32){
			//Render glyph texture over quad
			glBindTexture(GL_TEXTURE_2D, ch.textureID);
		}
		// Update content of VBO memory
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // Be sure to use glBufferSubData and not glBufferData

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		// Render quad
		glDrawArrays(GL_TRIANGLES, 0, 6);
		// Now advance cursors for next glyph (note that advance is number of 1/64 pixels)
		x += (ch.next >> 6) * width; // Bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))
	}
	glBindVertexArray(0);
	glBindTexture(GL_TEXTURE_2D, 0);
}