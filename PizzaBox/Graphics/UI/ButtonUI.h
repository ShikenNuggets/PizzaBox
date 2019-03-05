#ifndef BUTTON_UI_H
#define BUTTON_UI_H

#include "UIElement.h"
#include "Graphics/Shader.h"
#include "Graphics/Texture.h"
#include "Graphics/LowLevel/Buffer.h"
#include "Graphics/LowLevel/VAO.h"

namespace PizzaBox{
	class ButtonUI : public UIElement{
	public:
		ButtonUI(const std::string& name_, const Rect& rect_ = Rect(), const std::string& image_ = "DefaultButtonTexture", float transparency_ = 1.0f, Script* obj = nullptr);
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
		Shader* shader;
		VAO vao;
		Buffer vbo;
	};
}

#endif //!BUTTON_UI_H