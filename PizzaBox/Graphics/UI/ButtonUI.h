#ifndef BUTTON_UI_H
#define BUTTON_UI_H

#include "UIElement.h" 
#include "TextUI.h"
#include "ImageUI.h"
 
namespace PizzaBox{
	class ButtonUI : public UIElement{
	public:
		ButtonUI(const std::string& name_, const Rect& rect_ = Rect(), bool clamp = true, const std::string& image_ = "DefaultButtonTexture", Script* script_ = nullptr);
		ButtonUI(const std::string& name_, const UIEventFunc function_, const Rect& rect_ = Rect(), bool clamp = true, const std::string& image_ = "DefaultButtonTexture");
		~ButtonUI();

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render() override;
		
		inline void SetTransparency(float transparency_) { transparency = transparency_; }
		void AddText(std::string words);
	private:
		float transparency;
		std::string imageName;
		TextUI* text;
		ImageUI* image;
		bool Clamp;
	};
}

#endif //!BUTTON_UI_H