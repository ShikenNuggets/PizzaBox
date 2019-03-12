#include "ButtonUI.h"

#include <rttr/registration.h>

#include "Graphics/RenderEngine.h"
#include "Resource/ResourceManager.h"
#include "Tools/Debug.h"
#include "../../Math/Math.h"
using namespace PizzaBox;

//Suppress meaningless and unavoidable warning
#pragma warning( push )
#pragma warning( disable : 26444 )
RTTR_REGISTRATION{
	rttr::registration::class_<ButtonUI>("ButtonUI")
		.constructor<std::string>()
		.constructor<std::string, const Rect&, bool>()
		.constructor<std::string, const Rect&, bool, std::string>()
		.constructor<std::string, const Rect&, bool, std::string, Script*>()
		.method("Initialize", &ButtonUI::Initialize)
		.method("Destroy", &ButtonUI::Destroy)
		.method("Render", &ButtonUI::Render)
		.method("SetTransparency", &ButtonUI::SetTransparency)
		.method("AddText", &ButtonUI::AddText);
}
#pragma warning( pop )

ButtonUI::ButtonUI(const std::string& name_, const Rect& rect_, bool clamp_, const std::string& imageName_, Script* script_) : UIElement(name_, rect_, script_), transparency(1.0f), imageName(imageName_){
	image = new ImageUI(name_ + "Image", imageName_, rect, clampToScreen);
	SetTransparency(transparency); //Reset transparency on image and text
	//Centers button rect
	rect.x = rect.x - (rect.w / 2.0f);
	rect.y = rect.y + (rect.h / 2.0f);
	
	clampToScreen = clamp_;
	Clamp();

	text = nullptr;
}

ButtonUI::ButtonUI(const std::string& name_, const UIEventFunc& function_, const Rect& rect_, bool clamp_, const std::string& imageName_) : UIElement(name_, rect_, function_), transparency(1.0f), imageName(imageName_){
	image = new ImageUI(name_ + "Image", imageName_, rect, clampToScreen);
	SetTransparency(transparency); //Reset transparency on image and text
	//Centers button rect
	rect.x = rect.x - rect.w / 2.0f;
	rect.y = rect.y + rect.h / 2.0f;

	clampToScreen = clamp_;
	Clamp();

	text = nullptr;
}

ButtonUI::~ButtonUI(){
}

bool ButtonUI::Initialize(){
	if(image->Initialize() == false){
		return false;
	}

	if(text != nullptr){
		if(text->Initialize() == false){
			return false;
		}
	}

	return true;
}

void ButtonUI::Destroy(){
	if(image != nullptr){
		image->Destroy();
		delete image;
		image = nullptr;
	}

	if(text != nullptr){
		text->Destroy();
		delete text;
		text = nullptr;
	}
}

void ButtonUI::Render(){
	if(image != nullptr){
		image->Render();
	}

	if(text != nullptr){
		text->Render();
	}
}

void ButtonUI::AddText(const std::string& words_){
	Rect textRect = rect;
	textRect.w = rect.w / 2.0f;
	textRect.h = rect.h / 1.5f;
	textRect.x = rect.x + rect.w / 3.0f;
	textRect.y = rect.y - rect.h / 1.8f;

	if(text != nullptr){
		text->Destroy();
		delete text;
		text = nullptr;
	}

	text = new TextUI("ButtonText", textRect, clampToScreen, words_, "ArialFont");
	SetTransparency(transparency); //Reset transparency on image and text
}