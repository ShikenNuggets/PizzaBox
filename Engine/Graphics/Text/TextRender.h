#ifndef TEXT_RENDER_H
#define TEXT_RENDER_H

#include <glm/glm.hpp>

#include "../../Object/Component.h"
#include "Font.h"
#include "../Camera.h"
#include "../Shader.h"

namespace Vault{
	class TextRender : public Component{
	public:
		TextRender(const std::string fontResource_, const std::string text_, const float scale_ = 1.0f, const Color color_ = Color::White);
		~TextRender() override;

		bool Initialize(GameObject* go_) override;
		void Destroy() override;

		void Render(Camera* camera_);

	private:
		std::string fontResource;
		std::string text;
		float scale;
		Color color;
		Font* font;
		Shader* textShader;
		GLuint VAO;
		GLuint VBO;
	};
}

#endif //!TEXT_RENDER_H