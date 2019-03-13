#include "ButtonUI.h"

#include <rttr/registration.h>

#include "Graphics/RenderEngine.h"
#include "Math/Math.h"
#include "Resource/ResourceManager.h"
#include "Tools/Debug.h"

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

ButtonUI::ButtonUI(const std::string& name_, const Rect& rect_, bool clamp_, const std::string& imageName_, Script* script_) : UIElement(name_, rect_, script_), transparency(1.0f), imageName(imageName_), fontName("ArialFont"), text(""), textUI(nullptr), imageUI(nullptr){
	imageUI = new ImageUI(name_ + "Image", imageName_, rect, clampToScreen);
	SetTransparency(transparency); //Reset transparency on image and text
	//Centers button rect
	rect.x = rect.x - (rect.w / 2.0f);
	rect.y = rect.y + (rect.h / 2.0f);
	
	clampToScreen = clamp_;
	Clamp();
}

ButtonUI::ButtonUI(const std::string& name_, const UIEventFunc& function_, const Rect& rect_, bool clamp_, const std::string& imageName_) : UIElement(name_, rect_, function_), transparency(1.0f), imageName(imageName_), fontName("ArialFont"), text(""), textUI(nullptr), imageUI(nullptr){
	SetTransparency(transparency); //Reset transparency on image and text

	//Centers button rect
	rect.x = rect.x - (rect.w / 2.0f);
	rect.y = rect.y + (rect.h / 2.0f);

	clampToScreen = clamp_;
	Clamp();
}

ButtonUI::~ButtonUI(){
}

bool ButtonUI::Initialize(){
	Rect imageRect = rect;
	imageRect.x += rect.w / 2.0f;
	imageRect.y -= rect.h / 2.0f;

	imageUI = new ImageUI(name + "Image", imageName, imageRect, clampToScreen);
	if(imageUI->Initialize() == false){
		Debug::LogError("Could not initialize ImageUI!", __FILE__, __LINE__);
		return false;
	}

	Rect textRect = rect;
	textRect.w = rect.w / 2.0f;
	textRect.h = rect.h / 1.5f;
	textRect.x = rect.x + rect.w / 3.0f;
	textRect.y = rect.y - rect.h / 1.8f;

	textUI = new TextUI("ButtonText", textRect, clampToScreen, text, fontName);
	if(textUI->Initialize() == false){
		Debug::LogError("Could not initialize TextUI!", __FILE__, __LINE__);
		return false;
	}

	SetTransparency(transparency);

	return true;
}

void ButtonUI::Destroy(){
	if(imageUI != nullptr){
		imageUI->Destroy();
		delete imageUI;
		imageUI = nullptr;
	}

	if(textUI != nullptr){
		textUI->Destroy();
		delete textUI;
		textUI = nullptr;
	}
}

void ButtonUI::Render(){
	if(imageUI != nullptr){
		imageUI->Render();
	}

	if(textUI != nullptr){
		textUI->Render();
	}
}

void ButtonUI::AddText(const std::string& words_){
	text = words_;
	if(textUI != nullptr){
		textUI->SetText(words_);
	}
}