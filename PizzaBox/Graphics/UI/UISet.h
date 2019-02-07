#ifndef UI_SET_H
#define UI_SET_H

#include <string>
#include <vector>

#include "UIElement.h"

namespace PizzaBox{
	class UISet{
	public:
		UISet(std::string name_);
		~UISet();

		std::string name;
		std::vector<UIElement*> elements;

		bool Initialize();
		void Destroy();
		
		void Render();
	};
}

#endif //!UI_SET_H