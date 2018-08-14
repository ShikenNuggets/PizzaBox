#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H

#include <string>

namespace PizzaBox{
	class UIElement{
	public:
		UIElement(std::string name_) : name(name_){}
		virtual ~UIElement(){}

		std::string name;

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Render() = 0;
	};
}

#endif //!UI_ELEMENT_H