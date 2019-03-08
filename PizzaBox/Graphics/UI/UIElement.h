#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H

#include <string>
#include <functional>

#include "Math/Rect.h"
#include "Script/Script.h"

namespace PizzaBox{ 
	class UIElement{
	public:
		std::string name;
		Rect rect;

		UIElement(std::string name_, const Rect& rect_ = Rect(), Script* obj_ = nullptr) : name(name_), rect(rect_), isEnabled(true), script(obj_), function(nullptr){} 
		UIElement(const std::string& name_, const Rect& rect_, std::function<void(PizzaBox::UIEvent)>* function_) : name(name_), rect(rect_), isEnabled(true), script(nullptr), function(function_){}
		virtual ~UIElement(){} 

		inline void SetEnable(bool isEnabled_) { isEnabled = isEnabled_; };
		inline bool GetEnable() const{ return isEnabled; }; 

		inline Script* GetScript(){ return script; };
		inline std::function<void(PizzaBox::UIEvent)>* GetFunction(){ return function; }
		inline void SetScript(Script* script_){ script = script_; };
		inline void SetFunction(std::function<void(PizzaBox::UIEvent)>* function_){ function = function_; }

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Render() = 0;

		virtual void OnClick(){
			if(script != nullptr){
				script->OnUI(UIEvent::OnClick);
			}else if(function != nullptr){
				(*function)(UIEvent::OnRelease);
			}
		}

		virtual void OnRelease(){
			if(script != nullptr){
				script->OnUI(UIEvent::OnRelease);
			}else if(function != nullptr){
				(*function)(UIEvent::OnRelease);
			}
		}

	protected:
		Script* script;
		std::function<void(PizzaBox::UIEvent)>* function;
	private: 
		bool isEnabled;
	};

}

#endif //!UI_ELEMENT_H