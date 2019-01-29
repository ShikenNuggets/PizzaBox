#ifndef TEXT_UI_H
#define TEXT_UI_H

#include "UIElement.h"
#include "Graphics/Color.h"
#include "Graphics/Shader.h"
#include "Graphics/LowLevel/VAO.h"
#include "Graphics/LowLevel/Buffer.h"
#include "Graphics/Text/Font.h"

namespace PizzaBox{
	class TextUI : public UIElement{
	public:
		TextUI(std::string name_, const Rect& rect_, std::string text_, std::string fontName_, Color color_ = Color::White, Script* obj = nullptr);
		virtual ~TextUI() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;
		
		virtual void Render() override;

		std::string GetText();
		void SetText(std::string text_);

	private:
		std::string text;
		std::string fontName;
		Font* font;
		Shader* textShader;
		Color color;
		VAO vao;
		Buffer vbo;
		Uniform* textColorUniform;
		Uniform* projectionUniform;
	};
}

#endif //!TEXT_UI_H