#ifndef TEXT_UI_H
#define TEXT_UI_H

#include "UIElement.h"
#include "../Text/Font.h"
#include "../Shader.h"
#include "../Color.h"

namespace PizzaBox{
	class TextUI : public UIElement{
	public:
		TextUI(std::string name_, const Rect& rect_, std::string text_, std::string fontName_, Color color_ = Color::White, Script* obj = nullptr, void(Script::*function)() = nullptr);
		virtual ~TextUI() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;
		
		virtual void Render() override;

	private:
		std::string text;
		std::string fontName;
		Font* font;
		Shader* textShader;
		Color color;
		GLuint VAO;
		GLuint VBO;
	};
}

#endif //!TEXT_UI_H