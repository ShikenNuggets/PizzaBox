#ifndef TEXT_RENDER_H
#define TEXT_RENDER_H

#include "../../Object/Component.h"
#include "Font.h"
#include "../Camera.h"
#include "../Shader.h"
#include "../LowLevel/VAO.h"
#include "../LowLevel/Buffer.h"

namespace PizzaBox{
	class TextRender : public Component{
	public:
		TextRender(const std::string fontResource_, const std::string text_ = "TextRender", const float scale_ = 1.0f, const Color color_ = Color::White);
		~TextRender() override;

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		std::string GetText();
		float GetScale();
		Color GetColor();

		void SetText(const std::string text_);
		void SetScale(const float scale_);
		void SetColor(const Color& color_);

		void Render(Camera* camera_);

	private:
		std::string fontResource;
		std::string text;
		float scale;
		Color color;
		Font* font;
		Shader* textShader;
		VAO vao;
		Buffer vbo;
	};
}

#endif //!TEXT_RENDER_H