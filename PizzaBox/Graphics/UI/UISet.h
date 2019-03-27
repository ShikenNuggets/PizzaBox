#ifndef UI_SET_H
#define UI_SET_H

#include <string>
#include <vector>

#include "UIElement.h"

namespace PizzaBox{
	class UISet{
	public:
		UISet(const std::string& name_);
		~UISet();

		std::string name;
		std::vector<UIElement*> elements;

		bool Initialize();
		void Destroy();

		void AddElement(UIElement* element_);
		
		void Render();
	};
}

#endif //!UI_SET_H