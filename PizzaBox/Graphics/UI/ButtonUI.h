#ifndef BUTTON_UI_H
#define BUTTON_UI_H

#include "UIElement.h"
#include "../Texture.h"
#include "../Shader.h"
#include "../LowLevel/VAO.h"
#include "../LowLevel/Buffer.h"

namespace PizzaBox{
	class ButtonUI : public UIElement{
	public:
		ButtonUI(std::string name_, Rect rect_ = Rect(), std::string image_ = "DefaultButtonTexture", float transparency_ = 1.0f, Script* obj = nullptr);
		~ButtonUI();

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render() override;
		virtual void OnClick() override;
		virtual void OnRelease() override;
	private:
		float transparency;
		std::string text;
		std::string image;
		Texture* texture;
		Shader* textureShader;
		VAO vao;
		Buffer vbo;
	};
}

#endif //!BUTTON_UI_H