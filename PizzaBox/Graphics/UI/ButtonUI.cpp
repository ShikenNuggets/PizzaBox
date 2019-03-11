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
		.method("Render", &ButtonUI::Render);
}
#pragma warning( pop )

ButtonUI::ButtonUI(const std::string& name_, const Rect& rect_, bool clamp, const std::string& imageName_, Script* script_) : UIElement(name_, rect_, script_), transparency(1.0f), imageName(imageName_), Clamp(clamp){
	// Centers button rect
	rect.x = rect.x + rect.w / 2.0f;
	rect.y = rect.y + rect.h / 2.0f;
	if (Clamp = true) {
		if (rect.x - rect.w / 2.0f < 0.0f) {
			float difference = rect.x - rect.w / 2.0f;
			rect.x += Math::Abs(difference);
		}
		if (rect.x + rect.w / 2.0f > 1.0f) {
			float difference = rect.x + rect.w / 2.0f;
			rect.x -= Math::Abs(difference);
		}
		if (rect.y - rect.h / 2.0f < 0.0f) {
			float difference = rect.y - rect.h / 2.0f;
			rect.x += Math::Abs(difference);
		}
		if (rect.y + rect.h / 2.0f > 1.0f) {
			float difference = rect.y + rect.h / 2.0f;
			rect.x -= Math::Abs(difference);
		}
	} 
	 
	std::string newImageName = name_ + "Image";
	image = new ImageUI(newImageName, imageName_, rect, Clamp);
	text = nullptr; 
}

ButtonUI::ButtonUI(const std::string& name_, const UIEventFunc function_, const Rect& rect_, bool clamp, const std::string& imageName_) : UIElement(name_, rect_, function_), transparency(1.0f), imageName(imageName_), Clamp(clamp) {
	rect.x = rect.x + rect.w / 2.0f;
	rect.y = rect.y + rect.h / 2.0f;
	if (Clamp = true) {
		if (rect.x - rect.w / 2.0f < 0.0f) {
			float difference = rect.x - rect.w / 2.0f;
			rect.x += Math::Abs(difference);
		}
		if (rect.x + rect.w / 2.0f > 1.0f) {
			float difference = rect.x + rect.w / 2.0f;
			rect.x -= Math::Abs(difference);
		}
		if (rect.y - rect.h / 2.0f < 0.0f) {
			float difference = rect.y - rect.h / 2.0f;
			rect.x += Math::Abs(difference);
		}
		if (rect.y + rect.h / 2.0f > 1.0f) {
			float difference = rect.y + rect.h / 2.0f;
			rect.x -= Math::Abs(difference);
		}
	}
	std::string newImageName = name_ + "Image";
	image = new ImageUI(newImageName, imageName_, rect, Clamp);
	text = nullptr;
}

ButtonUI::~ButtonUI(){
}

bool ButtonUI::Initialize(){ 
	if (image->Initialize() == false) {
		return false;
	} 

	if (text != nullptr) {
		bool texInit = text->Initialize();
		if (texInit == false) {
			return false;
		}
	}

	return true;
}

void ButtonUI::Destroy(){ 
	if (image != nullptr) {
		image->Destroy();
		delete image;
		image = nullptr;
	}
	if (text != nullptr) {
		text->Destroy();
		delete text;
		text = nullptr;
	} 
}

void ButtonUI::Render(){
	if (image != nullptr) {
		image->Render();
	}
	if (text != nullptr) {
		text->Render();
	}
}

void ButtonUI::AddText(std::string words) {   
	Rect textRect = rect; 
	textRect.w = textRect.w / 2.0f;
	textRect.h = textRect.h / 1.5f;
	textRect.x = textRect.x - textRect.w / 5.0f;
	textRect.y = textRect.y - textRect.h / 6.0f;
	text = new TextUI("ButtonText", textRect, Clamp, words, "ArialFont");
}