#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H

#include <string>
#include "../../Math/Rect.h"
#include "../../Script/Script.h" 

namespace PizzaBox{ 
	class UIElement{
	public:
		std::string name;
		Rect rect;

		UIElement(std::string name_, const Rect& rect_ = Rect(), Script* obj= nullptr) : name(name_), rect(rect_), isEnabled(true){ script = obj; } 
		virtual ~UIElement(){} 

		inline void SetEnable(bool isEnabled_) { isEnabled = isEnabled_; };
		inline bool GetEnable() const{ return isEnabled; }; 

		inline Script* GetScript(){ return script; };
		inline void SetScript(Script* script_){ script = script_; };

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;

		virtual void Render() = 0;

		virtual void OnClick() {}
		virtual void OnRelease(){} 
	protected:
		Script* script;
	private: 
		bool isEnabled;
	};

}

#endif //!UI_ELEMENT_H