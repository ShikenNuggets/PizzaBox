#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H

#include <string>

#include "../../Math/Rect.h"

namespace PizzaBox{
	class UIElement{
	public:
		UIElement(std::string name_, const Rect& rect_ = Rect()) : name(name_), rect(rect_){}

		virtual ~UIElement(){}
		
		std::string name;
		Rect rect;
		inline void SetEnable(bool isEnabled_) {
			isEnabled = isEnabled_;
		};
		inline bool GetEnable() const{
			return isEnabled;
		};
		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Render() = 0;

	private:
		bool isEnabled;
	};

}

#endif //!UI_ELEMENT_H