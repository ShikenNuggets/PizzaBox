#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H

#include <string>

#include "../../Math/Rect.h"
#include "../../Script/Script.h"
#include <functional>
namespace PizzaBox{
	
	//template <class T>			//swap out script with T 
	class UIElement{
	public:
		UIElement(std::string name_, const Rect& rect_ = Rect(), Script* obj= nullptr, void(Script::*function)() = nullptr) : name(name_), rect(rect_), isEnabled(true){
			scrap = obj;
			clickFunction = function;
		}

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

		virtual void OnClick() {}
		virtual void OnRelease(){}
		
	protected:
		void(Script::*clickFunction)();
		Script* scrap;
	private:

		bool isEnabled;
	};

}

#endif //!UI_ELEMENT_H