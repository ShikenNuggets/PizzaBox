#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H

#include <string>

#include "../../Math/Rect.h"

namespace PizzaBox{
	class UIElement{
	public:
		UIElement(std::string name_) : name(name_){
			rect.x = 0.8f;
			rect.y = 0.925f;
			rect.w = 0.001f;
			rect.h = 0.00135f;
		}

		virtual ~UIElement(){}

		std::string name;
		Rect rect;

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Render() = 0;
	};
}

#endif //!UI_ELEMENT_H