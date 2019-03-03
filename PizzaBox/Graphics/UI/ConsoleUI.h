#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "UIElement.h"

namespace PizzaBox{
	class ConsoleUI : public UIElement{
	public:
		ConsoleUI(const Rect& rect_ = Rect());
		virtual ~ConsoleUI() override;

		virtual bool Initialize() override;
		virtual void Destroy() override;

		virtual void Render() override;
	};
}

#endif //!CONSOLE_UI_H