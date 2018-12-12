#ifndef IMAGE_UI_H
#define IMAGE_UI_H

#include "UIElement.h"
#include "../Texture.h"
#include "../Shader.h"
#include "../LowLevel/VAO.h"
#include "../LowLevel/Buffer.h"

namespace PizzaBox{
	class ImageUI : public UIElement{
	public:
		ImageUI(std::string name_, std::string textureName_, const Rect& rect_ = Rect(), float transparency_ = 1.0f, Script* obj = nullptr);
		virtual ~ImageUI() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render() override;
		virtual void OnClick() override;
		virtual void OnRelease() override;

		void SetTransparency(float transparency_);
	
	private: 
		float transparency; 
		std::string textureResource;
		Texture* texture;
		Shader* textureShader;
		VAO vao;
		Buffer vbo;
	};
}

#endif //!IMAGE_UI_H