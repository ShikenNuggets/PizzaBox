#ifndef BUTTON_UI_H
#define BUTTON_UI_H

#include "UIElement.h"

namespace PizzaBox{
	class ButtonUI : public UIElement{
	public:
		ButtonUI(std::string name_, Rect rect_ = Rect(), Script* obj = nullptr, void(Script::*function)() = nullptr);
		~ButtonUI();

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render() override;
		virtual void OnClick() override;
		virtual void OnRelease() override;
	private:

	};
}

#endif //!BUTTON_UI_H